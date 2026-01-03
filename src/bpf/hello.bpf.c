#include "vmlinux.h"
#include <bpf/bpf_helpers.h>

// 1. 声明许可证（必填，否则内核拒绝加载）
char LICENSE[] SEC("license") = "Dual BSD/GPL";

// 定义我们要传输的数据格式
struct event {
    u32 pid;
    char comm[64];
    char arg1[32];
    char arg2[32];
};

// 定义一个 RingBuffer 映射 (Map)
struct {
    __uint(type, BPF_MAP_TYPE_RINGBUF);
    __uint(max_entries, 256 * 1024); // 256 KB 的缓冲区
} rb SEC(".maps");


// 修改 handle_execve 接收参数的方式
SEC("tp/syscalls/sys_enter_execve")
int handle_execve(struct trace_event_raw_sys_enter *ctx) {
    struct event *e;
    e = bpf_ringbuf_reserve(&rb, sizeof(*e), 0);
    if (!e) return 0;

    e -> pid = bpf_get_current_pid_tgid() >> 32;

    // 获取可执行文件路径（我们之前已经做到了）
    bpf_probe_read_user_str(&e->comm, sizeof(e->comm), (const char *)ctx->args[0]);


    // 1. 获取 argv 数组的基地址 (args[1] 是 argv 指针)
    const char **argv = (const char **)ctx->args[1];

    // 2. 读出 argv[1] 的地址
    // 初始化指针为 NULL
    const char *arg1_ptr = NULL;
    const char *arg2_ptr = NULL;

    bpf_probe_read_user(&arg1_ptr, sizeof(arg1_ptr), &argv[1]);

    // 3. 将字符串内容拷贝到结构体中
    if (arg1_ptr) {
        long ret1 = bpf_probe_read_user_str(&e->arg1, sizeof(e->arg1), arg1_ptr);
        if (ret1 < 0) {
            bpf_printk("Failed to read arg1: %ld\n", ret1);
            // 赋值给arg1，为read_error
            strcpy(e->arg1, "read_error");
        }
    }
    // -- args2 -- 
    // 读出 argv[2] 的地址
    bpf_probe_read_user(&arg2_ptr, sizeof(arg2_ptr), &argv[2]);

    // 将字符串内容拷贝到结构体中
    if (arg2_ptr) {
        bpf_probe_read_user_str(&e->arg2, sizeof(e->arg2), arg2_ptr);
    }

    bpf_ringbuf_submit(e, 0);
    return 0;
}