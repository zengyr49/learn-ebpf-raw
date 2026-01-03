// 这里的名字 hello_bpf 可以自定义，但 include! 里的文件名必须和 build.rs 一致
mod hello_bpf {
    include!(concat!(env!("OUT_DIR"), "/hello.skel.rs"));
}

use anyhow::Result;
use hello_bpf::*; // 这里会引入自动生成的 HelloSkelBuilder
use std::time::Duration;
use std::thread;
use libbpf_rs::skel::{OpenSkel, Skel, SkelBuilder};
use libbpf_rs::OpenObject;
use std::mem::MaybeUninit;
use libbpf_rs::RingBufferBuilder;

#[repr(C)]
struct Event {
    pid: u32,
    comm: [u8; 64],
    arg1: [u8; 32],
    arg2: [u8; 32],
}

fn handle_event(data: &[u8]) -> i32 {
    if data.len() < std::mem::size_of::<Event>() {
        return 1;
    }

    let event = unsafe { &*(data.as_ptr() as *const Event) };
    
    // 关键步骤：转换并清洗字符串
    // let comm = std::str::from_utf8(&event.comm)
    //     .unwrap_or("unknown")
    //     .trim_matches(char::from(0)); // 去除末尾所有的空字符

    let parse_str = |data:&[u8]| {
        std::str::from_utf8(data)
        .unwrap_or("unknown")
        .trim_matches(char::from(0))
        .to_string()
    };
    
    let comm = parse_str(&event.comm);
    let arg1 = parse_str(&event.arg1);
    let arg2 = parse_str(&event.arg2);


    // 逻辑处理：简单的审计过滤
    let suspicious_apps = ["curl", "wget", "ssh", "scp"];
    println!("DEBUG: |{}|", comm);
    
    // 判断comm是否包含suspicious_apps中的任何一个
    if suspicious_apps.iter().any(|app| comm.contains(app)) {
        println!("⚠️  警报！发现可疑进程启动: PID {}, 命令: {}, arg1: {}, arg2: {}", event.pid, comm, arg1, arg2);
    } else {
        println!("✅ 正常进程: PID {}, 命令: {}, arg1: {}, arg2: {}", event.pid, comm, arg1, arg2);
    }
    0
}

fn main() -> Result<()> {
    // 1. 打开 BPF 骨架
    let mut skel_builder = HelloSkelBuilder::default();

    // 准备一个未初始化的内存空间
    let mut open_object = MaybeUninit::<OpenObject>::uninit();

    let open_skel = skel_builder.open(&mut open_object)?;

    // 2. 加载到内核
    let mut skel = open_skel.load()?;

    // 3. 挂载钩子
    skel.attach()?;

    // 1. 创建一个 RingBuffer 管理器
    let mut rb_builder = RingBufferBuilder::new();
    
    // 2. 将我们内核里的映射 "rb" 和处理函数关联起来
    // 注意：这里的 "rb" 必须和 C 代码中定义的 map 名字一致
    rb_builder.add(&skel.maps.rb, handle_event)?;
    
    let rb = rb_builder.build()?;

    println!("正在监听内核事件...");

    // 3. 循环轮询 (Poll) 数据
    loop {
        // 等待 100 毫秒，如果有数据就调用 handle_event
        rb.poll(Duration::from_millis(100))?;
    }
}