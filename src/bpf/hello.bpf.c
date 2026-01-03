#include "vmlinux.h"
#include <bpf/bpf_helpers.h>

// 1. 声明许可证（必填，否则内核拒绝加载）
char LICENSE[] SEC("license") = "Dual BSD/GPL";

// 定义我们要传输的数据格式
struct event {
    u32 pid;
    char comm[64];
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

    e->pid = bpf_get_current_pid_tgid() >> 32;

    // 重点：ctx->args[0] 存储的是可执行文件的路径字符串指针
    // 我们把这个路径读到 e->comm 里
    const char *pathname = (const char *)ctx->args[0];
    bpf_probe_read_user_str(&e->comm, sizeof(e->comm), pathname);

    bpf_ringbuf_submit(e, 0);
    return 0;
}