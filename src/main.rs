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

    println!("BPF 程序已启动！");
    println!("请在另一个终端运行: sudo cat /sys/kernel/debug/tracing/trace_pipe");

    // 4. 防止程序退出
    loop {
        thread::sleep(Duration::from_secs(1));
    }
}