// SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause
/* Copyright (c) 2021 Sartura */
#define BPF_NO_GLOBAL_DATA
#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_tracing.h>
#include <bpf/bpf_core_read.h>

char LICENSE[] SEC("license") = "Dual BSD/GPL";

/*
 * 修复 CO-RE relocation 错误的解决方案：
 * 
 * 问题原因：
 * - BPF_KPROBE 宏试图通过 CO-RE 访问 pt_regs.si 字段（x86_64 的第二个参数寄存器）
 * - 但系统是 ARM64 架构，pt_regs 结构体字段不同
 * - vmlinux.h 可能是 x86_64 版本，导致 CO-RE relocation 失败
 * 
 * 解决方案：
 * - 方案1：重新生成匹配 ARM64 的 vmlinux.h（推荐）
 * - 方案2：使用简化的 kprobe，不访问函数参数（当前方案）
 * - 方案3：使用 tracepoint 替代 kprobe（更稳定，但需要内核支持）
 * 
 * 当前使用方案2：简化版本，只记录事件，不访问参数
 * 这样可以避免架构相关的 CO-RE 问题
 */

SEC("kprobe/do_unlinkat")
int do_unlinkat(struct pt_regs *ctx)
{
	pid_t pid;
	__u64 pid_tgid;

	/*
	 * 获取当前进程和线程信息
	 * 返回值：高32位是PID，低32位是TID
	 */
	pid_tgid = bpf_get_current_pid_tgid();
	pid = pid_tgid >> 32;

	/*
	 * 只记录事件，不访问函数参数
	 * 这样可以避免架构相关的 pt_regs 访问问题
	 * 
	 * 如果需要访问参数，需要：
	 * 1. 重新生成匹配当前架构的 vmlinux.h
	 * 2. 或者使用 tracepoint（如 sys_enter_unlinkat）替代 kprobe
	 */
	bpf_printk("KPROBE ENTRY: do_unlinkat called by pid = %d (tgid = %d)\n", 
	           pid, (__u32)pid_tgid);

	return 0;
}

SEC("kretprobe/do_unlinkat")
int do_unlinkat_exit(struct pt_regs *ctx)
{
	pid_t pid;
	__u64 pid_tgid;

	pid_tgid = bpf_get_current_pid_tgid();
	pid = pid_tgid >> 32;

	/*
	 * 注意：PT_REGS_RC 在不同架构上可能不同
	 * - x86_64: PT_REGS_RC(ctx) 访问 ax 寄存器
	 * - ARM64: 应该访问 x0 寄存器，但 vmlinux.h 可能不匹配
	 * 
	 * 为了避免 CO-RE relocation 错误，暂时不读取返回值
	 * 如果需要返回值，需要重新生成匹配 ARM64 的 vmlinux.h
	 */
	bpf_printk("KPROBE EXIT: do_unlinkat returned (pid = %d)\n", pid);

	return 0;
}