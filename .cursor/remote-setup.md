# Cursor Remote Explorer 配置指南

## 已完成的配置

✅ SSH 配置文件已修复
✅ OrbStack Ubuntu 虚拟机 SSH 连接已测试成功

## 在 Cursor 中配置 Remote Explorer

### 方法 1：通过 Remote Explorer 面板（推荐）

1. **打开 Remote Explorer**
   - 按 `Cmd+Shift+P` (macOS) 打开命令面板
   - 输入 "Remote-SSH: Connect to Host"
   - 或者点击左侧边栏的 "Remote Explorer" 图标

2. **添加新的 SSH 主机**
   - 在 Remote Explorer 面板中，点击 "SSH Targets" 旁边的 `+` 按钮
   - 或者选择 "Add New SSH Host..."
   - 输入：`ubuntu@orb`
   - 选择配置文件：`~/.ssh/config`

3. **连接到 Ubuntu 虚拟机**
   - 在 SSH Targets 列表中，找到 `ubuntu@orb`
   - 点击旁边的文件夹图标（在新窗口中打开）或连接图标
   - 选择平台：Linux
   - 等待连接建立

### 方法 2：通过命令面板

1. 按 `Cmd+Shift+P` 打开命令面板
2. 输入 "Remote-SSH: Connect to Host"
3. 选择 `ubuntu@orb`
4. 选择 "Linux" 作为平台

### 配置终端使用 OrbStack Ubuntu

连接成功后，在 Cursor 中：

1. **打开集成终端**
   - 按 `` Ctrl+` `` 或 `View > Terminal`
   - 终端会自动使用远程 Ubuntu 环境

2. **验证终端环境**
   ```bash
   uname -a
   cat /etc/os-release
   ```

## SSH 连接信息

- **主机名**: `orb`
- **用户名**: `ubuntu` (或你的 macOS 用户名)
- **端口**: `32222` (由 OrbStack 自动管理)
- **配置文件**: `~/.ssh/config`

## 连接命令（手动测试）

```bash
ssh ubuntu@orb
```

## 故障排除

如果连接失败：

1. **检查 OrbStack 是否运行**
   ```bash
   orbctl status
   ```

2. **检查 Ubuntu 虚拟机状态**
   ```bash
   orbctl list
   ```

3. **测试 SSH 连接**
   ```bash
   ssh -v ubuntu@orb
   ```

4. **重新生成 SSH 密钥**（如果需要）
   ```bash
   ssh-keygen -t ed25519 -f ~/.orbstack/ssh/id_ed25519
   ```

## 注意事项

- OrbStack 的 SSH 配置会自动管理，无需手动修改
- 使用 `ubuntu@orb` 连接到 Ubuntu 虚拟机
- 如果需要 root 权限，使用 `root@ubuntu@orb`
- 连接后，Cursor 的终端和文件系统都会使用远程 Ubuntu 环境

