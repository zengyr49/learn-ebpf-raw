#include "vmlinux.h"
#include <bpf/bpf_helpers.h>

// 1. 声明许可证（必填，否则内核拒绝加载）
char LICENSE[] SEC("license") = "Dual BSD/GPL";

// 2. 定义挂载点
// 这里使用的是 Tracepoint（跟踪点），监听系统调用 execve 的进入
SEC("tp/syscalls/sys_enter_execve")
int handle_execve(void *ctx) {
    // 3. 在内核日志中打印信息
    bpf_printk("Hello from eBPF! A new process is starting.\n");
    return 0;
}