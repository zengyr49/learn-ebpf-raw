use libbpf_cargo::SkeletonBuilder;
use std::env;
use std::path::PathBuf;

fn main() {
    // 1. 定义输出路径：target/.../hello.skel.rs
    let out = PathBuf::from(env::var("OUT_DIR").unwrap()).join("hello.skel.rs");

    // 2. 编译 C 代码并生成 Rust 骨架
    SkeletonBuilder::new()
        .source("src/bpf/hello.bpf.c")
        .build_and_generate(&out)
        .unwrap();

    // 3. 告诉 Cargo 如果 C 代码变了就重新构建
    println!("cargo:rerun-if-changed=src/bpf/hello.bpf.c");
}