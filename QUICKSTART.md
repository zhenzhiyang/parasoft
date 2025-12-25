# Parasoft C/C++test 快速开始指南

本指南介绍如何使用 Parasoft C/C++test 对 Nebula 和 VMM 项目进行静态代码分析。

---

## 一、系统概述

### 1.1 支持的项目

- **Nebula HEE/TEE**: 基于 Zircon 的可信执行环境
- **VMM (76/78 平台)**: 虚拟机监控器
  - 76 平台：MT8676 芯片
  - 78 平台：MT8678 芯片

### 1.2 目录结构

```
/home/nebula/Parasoft/
├── cpptest/                    # Parasoft 工具安装目录
├── properties/                 # 扫描规则配置
│   ├── 26262-2025-01-16.properties
│   ├── nebula.properties
│   └── vmm.properties
├── bdf/                        # BDF 文件存储（统一管理）
│   ├── nebula_hee.bdf
│   ├── nebula_tee.bdf
│   └── vmm.bdf
├── report/                     # 扫描报告输出
├── Proj/                       # Eclipse 工作空间
└── shell/                      # 脚本工具集
    ├── config.env              # 统一配置文件
    ├── generate.sh             # BDF 生成
    ├── scan_code.sh            # 代码扫描
    ├── scan_patch.sh           # Patch 扫描
    ├── clean.sh                # 清理工具
    ├── jenkins_scan.sh         # Jenkins CI 主脚本
    ├── identify_module.sh      # 模块识别
    └── analyze_patch_violations.sh  # 违规分析
```

---

## 二、环境配置

### 2.1 配置文件

所有配置集中在 `/home/nebula/Parasoft/shell/config.env`：

```bash
# Parasoft 安装路径
export PARASOFT_ROOT=/home/nebula/Parasoft
export CPPTEST_HOME=${PARASOFT_ROOT}/cpptest
export PARASOFT_BDF_DIR=${PARASOFT_ROOT}/bdf

# Nebula 项目路径
export NEBULA_ROOT=/home/nebula/grpower/workspace/nebula
export NEBULA_HEE_BDF=${PARASOFT_BDF_DIR}/nebula_hee.bdf
export NEBULA_TEE_BDF=${PARASOFT_BDF_DIR}/nebula_tee.bdf

# VMM 项目路径
export VMM_ROOT=/home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/vmm
export VMM_BDF=${PARASOFT_BDF_DIR}/vmm.bdf

# Gerrit 配置
export GERRIT_HOST=gerrit.grt.sy
export GERRIT_PORT=29418
export GERRIT_USER=yangzz

# VMM Gerrit (76 平台 - Port 29419)
export GERRIT_HOST_VMM=www.goldenriver.com.cn
export GERRIT_PORT_VMM=29419
export GERRIT_PROJECT_VMM=grt

# GRT Gerrit (78 平台 - Port 29420)
export GERRIT_HOST_GRT=www.goldenriver.com.cn
export GERRIT_PORT_GRT=29420
export GERRIT_PROJECT_GRT=yocto/src/hypervisor/grt
```

### 2.2 验证环境

```bash
# 加载配置
source /home/nebula/Parasoft/shell/config.env

# 验证路径
echo "Nebula: $NEBULA_ROOT"
echo "VMM: $VMM_ROOT"
echo "Cpptest: $CPPTEST_HOME"
echo "BDF Dir: $PARASOFT_BDF_DIR"
```

---

## 三、生成 BDF 文件

BDF (Build Data File) 包含编译上下文信息，是静态分析的基础。

### 3.1 使用方法

```bash
# 语法
/home/nebula/Parasoft/shell/generate.sh <module>

# 模块: hee | tee | vmm
```

### 3.2 生成示例

```bash
# 生成 Nebula HEE 的 BDF
/home/nebula/Parasoft/shell/generate.sh hee

# 生成 Nebula TEE 的 BDF
/home/nebula/Parasoft/shell/generate.sh tee

# 生成 VMM 的 BDF
/home/nebula/Parasoft/shell/generate.sh vmm
```

**生成位置**: `/home/nebula/Parasoft/bdf/<module>.bdf`

### 3.3 注意事项

- **首次运行 VMM**: 会自动配置 Bazel 集成（添加 cpptest 仓库配置）
- **BDF 可重复使用**: 无需每次扫描都重新生成
- **何时重新生成**:
  - 代码结构变化（新增/删除文件）
  - 编译配置变化（修改 Makefile/BUILD 文件）
  - 依赖库更新

---

## 四、执行静态分析扫描

### 4.1 扫描整个模块

```bash
# 扫描整个 Nebula HEE
/home/nebula/Parasoft/shell/scan_code.sh hee

# 扫描整个 Nebula TEE
/home/nebula/Parasoft/shell/scan_code.sh tee

# 扫描整个 VMM
/home/nebula/Parasoft/shell/scan_code.sh vmm
```

### 4.2 扫描指定目录

```bash
# 扫描 Nebula HEE 的 kernel/vm 目录
/home/nebula/Parasoft/shell/scan_code.sh hee kernel/vm

# 扫描 Nebula TEE 的 kernel/lib 目录
/home/nebula/Parasoft/shell/scan_code.sh tee kernel/lib

# 扫描 VMM 的 nbl_vmm 模块
/home/nebula/Parasoft/shell/scan_code.sh vmm nbl_vmm
```

### 4.3 查看扫描报告

**报告位置**: `/home/nebula/Parasoft/report/scan_<module>_<path>_<timestamp>.html`

```bash
# 列出所有报告
ls -lh /home/nebula/Parasoft/report/

# 在浏览器中打开报告
firefox /home/nebula/Parasoft/report/scan_hee_kernel_vm_20251224_143022.html
```

---

## 五、清理工具

### 5.1 使用方法

```bash
# 语法
/home/nebula/Parasoft/shell/clean.sh <module> <type>
/home/nebula/Parasoft/shell/clean.sh all

# 模块: hee | tee | vmm | all
# 类型: all | bdf | build
```

### 5.2 清理示例

```bash
# 清理 HEE 的所有内容（build + BDF + workspace）
/home/nebula/Parasoft/shell/clean.sh hee all

# 只清理 HEE 的 BDF
/home/nebula/Parasoft/shell/clean.sh hee bdf

# 只清理 HEE 的 build
/home/nebula/Parasoft/shell/clean.sh hee build

# 清理 VMM 的所有内容
/home/nebula/Parasoft/shell/clean.sh vmm all

# 清理所有模块的所有内容
/home/nebula/Parasoft/shell/clean.sh all
```

---

## 六、Jenkins CI 集成（自动化 Patch 扫描）

### 6.1 工作原理

```
开发者提交 patch 到 Gerrit
    ↓
Gerrit Trigger 触发 Jenkins
    ↓
Jenkins 设置环境变量
  - GERRIT_CHANGE_NUMBER
  - GERRIT_PATCHSET_NUMBER
  - GERRIT_PROJECT
  - GERRIT_BRANCH
    ↓
jenkins_scan.sh 执行
    ↓
1. 根据 GERRIT_PROJECT 判断平台
   - Nebula: gerrit.grt.sy:29418
   - VMM 76: www.goldenriver.com.cn:29419
   - VMM 78: www.goldenriver.com.cn:29420
    ↓
2. 切换仓库到目标分支
    ↓
3. identify_module.sh 识别模块
   - 从 Gerrit ��取修改的文件列表
   - 根据文件路径判断模块（hee/tee/vmm）
    ↓
4. scan_patch.sh 扫描每个模块
   - 应用 patch
   - 只扫描修改的文件
   - 生成报告
    ↓
5. analyze_patch_violations.sh 分析违规
   - 只报告修改行的违规
   - 统计新增违规数量
    ↓
返回结果给 Jenkins
  - Exit code 0: 扫描成功
  - Exit code 1: 扫描失败
```

### 6.2 支持的平台

| 平台 | Gerrit 服务器 | 端口 | 项目名称 |
|------|--------------|------|---------|
| Nebula | gerrit.grt.sy | 29418 | zircon |
| VMM 76 | www.goldenriver.com.cn | 29419 | grt |
| VMM 78 | www.goldenriver.com.cn | 29420 | yocto/src/hypervisor/grt |

### 6.3 Jenkins Job 配置

**构建步骤**：

```bash
#!/bin/bash
/home/nebula/Parasoft/shell/jenkins_scan.sh
```

**环境变量**（由 Gerrit Trigger 自动提供）：
- `GERRIT_CHANGE_NUMBER`: Patch 编号
- `GERRIT_PATCHSET_NUMBER`: Patchset 编号
- `GERRIT_PROJECT`: 项目名称
- `GERRIT_BRANCH`: 目标分支

### 6.4 手动测试 Patch 扫描

```bash
# 测试 Nebula patch
export GERRIT_CHANGE_NUMBER=17744
export GERRIT_PATCHSET_NUMBER=8
export GERRIT_PROJECT=zircon
export GERRIT_BRANCH=release-spm.mt8676_2OS
/home/nebula/Parasoft/shell/jenkins_scan.sh

# 测试 VMM 76 平台 patch
export GERRIT_CHANGE_NUMBER=7960
export GERRIT_PATCHSET_NUMBER=1
export GERRIT_PROJECT=grt
export GERRIT_BRANCH=release-spm.76-2os_Dev
/home/nebula/Parasoft/shell/jenkins_scan.sh

# 测试 VMM 78 平台 patch
export GERRIT_CHANGE_NUMBER=1234
export GERRIT_PATCHSET_NUMBER=1
export GERRIT_PROJECT=yocto/src/hypervisor/grt
export GERRIT_BRANCH=release-spm.78-2os_Dev
/home/nebula/Parasoft/shell/jenkins_scan.sh
```

### 6.5 输出示例

```
Scanning patch 7960/1
Target branch: release-spm.76-2os_Dev
Gerrit project: grt

Preparing repository...
Switching VMM to branch: release-spm.76-2os_Dev
VMM repository ready at: /home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/vmm

Scanning patch 7960/1 (vmm)
Using 76 platform Gerrit: www.goldenriver.com.cn:29419

Changed files:
  nbl_vmm/main.cc

Modules to scan: vmm

Scanning module: vmm
Modified files:
  nbl_vmm/main.cc
Running Parasoft scan...
Files Checked: 1/1
Violations Found: 3
SUCCESS: vmm scan completed

Analyzing module: vmm
New violations: 3
  Line 123: [MISRA2012-RULE-8_13] Pointer parameter could be pointer to const
  Line 145: [MISRA2012-RULE-10_4] Incompatible essential types
  Line 167: [CERT-C-DCL16] Use 'L', not 'l', to indicate a long value

Total new violations: 3
```

---

## 七、常用命令速查

### 7.1 生成 BDF

```bash
/home/nebula/Parasoft/shell/generate.sh hee    # Nebula HEE
/home/nebula/Parasoft/shell/generate.sh tee    # Nebula TEE
/home/nebula/Parasoft/shell/generate.sh vmm    # VMM
```

### 7.2 扫描代码

```bash
# 扫描整个模块
/home/nebula/Parasoft/shell/scan_code.sh hee
/home/nebula/Parasoft/shell/scan_code.sh tee
/home/nebula/Parasoft/shell/scan_code.sh vmm

# 扫描指定目录
/home/nebula/Parasoft/shell/scan_code.sh hee kernel/vm
/home/nebula/Parasoft/shell/scan_code.sh tee kernel/lib
/home/nebula/Parasoft/shell/scan_code.sh vmm nbl_vmm
```

### 7.3 清理

```bash
/home/nebula/Parasoft/shell/clean.sh hee all   # 清理 HEE 所有
/home/nebula/Parasoft/shell/clean.sh hee bdf   # 只清理 HEE BDF
/home/nebula/Parasoft/shell/clean.sh vmm build # 只清理 VMM build
/home/nebula/Parasoft/shell/clean.sh all       # 清理所有
```

### 7.4 Jenkins CI

```bash
# 需要设置环境变量
export GERRIT_CHANGE_NUMBER=<change-number>
export GERRIT_PATCHSET_NUMBER=<patchset-number>
export GERRIT_PROJECT=<project-name>
export GERRIT_BRANCH=<branch-name>
/home/nebula/Parasoft/shell/jenkins_scan.sh
```

---

## 八、故障排查

### 8.1 BDF 生成失败

**问题**: `ERROR: BDF file not generated`

**解决方案**:
1. 检查项目路径是否正确：
   ```bash
   ls -la $NEBULA_ROOT
   ls -la $VMM_ROOT
   ```
2. 检查编译环境是否正常：确保项目可以正常编译
3. 对于 VMM，检查 Bazel 是否可用：
   ```bash
   cd $VMM_ROOT
   bazel --version
   ```

### 8.2 扫描失败 - BDF 不存在

**问题**: `ERROR: BDF not found`

**解决方案**:
1. 先生成 BDF：
   ```bash
   /home/nebula/Parasoft/shell/generate.sh <module>
   ```
2. 验证 BDF 存在：
   ```bash
   ls -lh /home/nebula/Parasoft/bdf/
   ```

### 8.3 VMM 扫描失败 - 找不到头文件

**问题**: `fatal error: 'functional' file not found`

**解决方案**:
- VMM 的编译器选项已在 `vmm.properties` 中配置
- 如果仍然失败，检查 cache 路径是否存在：
  ```bash
  ls -la /home/nebula/tmp/sdk_cache_8676/external/nbl_sdk/toolchains/clang/include/c++/v1/
  ```

### 8.4 Jenkins 扫描 - 无法连接 Gerrit

**问题**: `ssh: connect to host ... port ... : Connection refused`

**解决方案**:
1. 检查 SSH 密钥配置：
   ```bash
   ssh -p 29418 yangzz@gerrit.grt.sy gerrit version
   ssh -p 29419 yangzz@www.goldenriver.com.cn gerrit version
   ssh -p 29420 yangzz@www.goldenriver.com.cn gerrit version
   ```
2. 确认 `config.env` 中的 Gerrit 配置正确

### 8.5 Jenkins 扫描 - 模块识别错误

**问题**: `ERROR: No modules identified`

**解决方案**:
1. 检查 `GERRIT_PROJECT` 环境变量是否正确设置
2. 手动测试模块识别：
   ```bash
   export GERRIT_PROJECT=grt
   /home/nebula/Parasoft/shell/identify_module.sh <change> <patchset>
   ```

### 8.6 Patch 扫描 - BDF 被删除

**问题**: `Invalid -bdf parameter, importing projects failed`

**解决方案**:
- BDF 现在统一存放在 `/home/nebula/Parasoft/bdf/`，不会被 `git clean -fd` 删除
- 如果仍然出现问题，检查 BDF 路径配置：
  ```bash
  echo $VMM_BDF
  ls -la $VMM_BDF
  ```

---

## 九、高级配置

### 9.1 修改扫描规则

编辑规则配置文件：
```bash
vim /home/nebula/Parasoft/properties/26262-2025-01-16.properties
```

### 9.2 添加新的 Gerrit 服务器

编辑配置文件：
```bash
vim /home/nebula/Parasoft/shell/config.env
```

添加新的 Gerrit 配置：
```bash
export GERRIT_HOST_NEW=<host>
export GERRIT_PORT_NEW=<port>
export GERRIT_PROJECT_NEW=<project>
```

修改 `identify_module.sh` 添加新的判断逻辑。

### 9.3 配置 Git Remote（多平台支持）

VMM 项目支持 76 和 78 两个平台，通过不同的 git remote 访问：

```bash
cd /home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676

# 查看现有 remote
git remote -v

# 添加 78 平台 remote（如果不存在）
git remote add grt-mt8678 ssh://yangzz@www.goldenriver.com.cn:29420/yocto/src/hypervisor/grt

# 获取 78 平台分支
git fetch grt-mt8678

# 切换到 78 平台分支
git checkout -b local-78-branch grt-mt8678/release-spm.78-2os_Dev
```

---

## 十、脚本架构说明

### 10.1 脚本列表

| 脚本 | 功能 | 使用场景 |
|------|------|---------|
| `config.env` | 统一配置文件 | 所有脚本加载 |
| `generate.sh` | 生成 BDF 文件 | 首次使用或代码结构变化 |
| `scan_code.sh` | 扫描指定代码 | 手动扫描、开发调试 |
| `scan_patch.sh` | 扫描 Gerrit patch | Jenkins CI 调用 |
| `clean.sh` | 清理工具 | 清理 build/BDF/workspace |
| `jenkins_scan.sh` | Jenkins CI 主脚本 | Jenkins 自动触发 |
| `identify_module.sh` | 识别扫描模块 | jenkins_scan.sh 调用 |
| `analyze_patch_violations.sh` | 分析违规 | jenkins_scan.sh 调用 |

### 10.2 工作流程

**手动扫描流程：**
```
generate.sh → scan_code.sh → 查看报告
```

**Jenkins CI 流程：**
```
jenkins_scan.sh
  ↓
准备仓库（切换分支）
  ↓
identify_module.sh（识别模块）
  ↓
scan_patch.sh（扫描每个模块）
  ↓
analyze_patch_violations.sh（分析违规）
  ↓
返回结果
```

---

## 十一、最佳实践

### 11.1 BDF 管理

- ✅ BDF 统一存放在 `/home/nebula/Parasoft/bdf/`
- ✅ 定期重新生成 BDF（每周或代码大改后）
- ✅ 不要手动修改 BDF 文件

### 11.2 扫描策略

- ✅ 开发阶段：使用 `scan_code.sh` 扫描特定目录
- ✅ 提交前：本地运行 patch 扫描测试
- ✅ CI/CD：Jenkins 自动扫描所有 patch

### 11.3 报告管理

- ✅ 定期清理旧报告：`rm -rf /home/nebula/Parasoft/report/*_202412*`
- ✅ 重要报告备份到其他位置
- ✅ 使用时间戳区分不同扫描

### 11.4 多平台开发

- ✅ 配置好两个 git remote（76 和 78 平台）
- ✅ 明确当前工作的平台和分支
- ✅ 提交 patch 前确认目标 Gerrit 服务器

---

## 十二、联系与支持

- **配置问题**: 检查 `/home/nebula/Parasoft/shell/config.env`
- **扫描问题**: 查看 `/home/nebula/Parasoft/report/` 中的详细报告
- **Jenkins 问题**: 检查 Jenkins 构建日志和环境变量

---

**文档版本**: 2.0
**最后更新**: 2025-12-24
**维护者**: Parasoft 集成团队
