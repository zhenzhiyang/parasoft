# Nebula 静态代码检查操作指南

## 环境信息
- **Nebula 项目路径**: `/home/nebula/grpower/workspace/nebula/`
- **Parasoft Cpptest 路径**: `/data/cpptest/`
- **当前配置**: venus-hee (已配置)

---

## 第一步：生成 BDF 文件（Build Data File）

### 1.1 进入 Nebula 项目目录
```bash
cd /home/nebula/grpower/workspace/nebula
```

### 1.2 设置环境变量和路径
```bash
# 添加 cpptest 工具到 PATH
export PATH=/data/cpptest/bin:$PATH

# 设置 jiri 和环境脚本
export PATH=.jiri_root/bin:$PATH
source ./scripts/env.sh
source ./scripts/fx-env.sh
```

### 1.3 清理之前的编译产物（重要！）
```bash
# 清理编译产物
rm -rf third_party/ree-trusty/nbl_sdk/nbl_sdk/build
rm -rf third_party/ree-trusty/nbl_sdk/nbl_sdk/.cxx
rm -rf third_party/otrp/nbl_otrp_sdk/app/.cxx
rm -rf bazel out

# 删除旧的 BDF 文件（如果存在）
rm -f *.bdf
```

### 1.4 生成 venus-tee 的 BDF 文件
```bash
# 配置为 venus-tee
export JAVA_HOME=/usr/lib/jvm/java-11-openjdk-amd64
export PATH=$JAVA_HOME/bin:$PATH
fx set-venus venus-tee

# 使用 cpptesttrace 包裹编译命令生成 BDF
cpptesttrace \
  --cpptesttraceProjectName=nebula_tee \
  --cpptesttraceOutputFile=/home/nebula/grpower/workspace/nebula/nebula_tee.bdf \
  fx full-build
```

### 1.5 生成 venus-hee 的 BDF 文件
```bash
# 清理（如果需要重新生成 HEE 的 BDF）
# 注意：如果只是切换配置，可能不需要完全清理

# rm -rf bazel out

# 配置为 venus-hee
fx set-venus venus-hee

# 使用 cpptesttrace 包裹编译命令生成 BDF
cpptesttrace \
  --cpptesttraceProjectName=nebula_hee \
  --cpptesttraceOutputFile=/home/nebula/grpower/workspace/nebula/nebula_hee.bdf \
  fx full-build
```

### 1.6 验证 BDF 文件生成
```bash
ls -lh *.bdf
```

**预期输出**：应该能看到生成的 BDF 文件
```
-rw-r--r-- 1 nebula nebula XXM Date nebula_tee.bdf
-rw-r--r-- 1 nebula nebula XXM Date nebula_hee.bdf
```

---

## 第二步：使用命令行运行静态分析

### 2.1 准备工作空间和配置文件

根据你提供的命令，需要准备：
- **工作空间目录**: `/home/nebula/Parasoft/Proj`（如果不存在需要创建）
- **配置文件**: MISRA 规则配置文件
- **报告输出目录**: `/home/nebula/Parasoft/report`

```bash
# 创建必要的目录
mkdir -p /home/nebula/Parasoft/Proj
mkdir -p /home/nebula/Parasoft/report
```

### 2.2 运行静态分析命令（基于你提供的命令修改）

#### 分析 venus-hee 项目（示例）
```bash
/data/cpptest/cpptestcli \
  -data "/home/nebula/Parasoft/Proj" \
  -resource "/nebula_hee/zircon/kernel/vm" \
  -settings "/home/nebula/Parasoft/properties/nebula.properties" \
  -bdf "/home/nebula/grpower/workspace/nebula/nebula_hee.bdf" \
  -config "/home/nebula/Parasoft/properties/26262-2025-01-16.properties" \
  -report /home/nebula/Parasoft/report/nebula_tee_misra_2012.html
```

#### 分析 venus-tee 项目（示例）
```bash
/data/cpptest/cpptestcli \
  -data "/home/nebula/Parasoft/Proj" \
  -resource "/nebula_tee/zircon/kernel" \
  -settings "/home/nebula/Parasoft/Proj/tuv_hee.properties" \
  -bdf "/home/nebula/grpower/workspace/nebula/nebula_tee.bdf" \
  -config "/home/nebula/Parasoft/Proj/26262-2025-01-16.properties" \
  -report /home/nebula/Parasoft/report/nebula_tee_misra_2012.html
```

### 2.3 命令参数说明
- `-data`: 工作空间目录
- `-resource`: 要分析的资源路径（相对于项目根目录）
- `-settings`: 项目设置文件（properties 格式）
- `-bdf`: BDF 文件路径
- `-config`: 使用的规则配置（可以是内置配置或自定义配置文件）
- `-report`: 输出报告路径（支持 HTML、XML、PDF 等格式）

### 2.4 查看分析报告
```bash
# 查看生成的报告
ls -lh /home/nebula/Parasoft/report/

# 在浏览器中打开 HTML 报告（如果是 GUI 环境）
# 或者复制到本地机器查看
```


# Thyp-sdk 静态代码检查操作指南

## 环境信息
- **Thyp-sdk 项目路径**: `/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/`
- **VMM 项目路径**: `/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm/`
- **Parasoft Cpptest 路径**: `/data/cpptest/`
- **构建系统**: Bazel

---

## 第一步：一次性配置（Bazel 集成）

### 重要说明
- **BDF 复用性**: 只要生成了 BDF，就无须再执行生成 BDF 的命令，即使 clean 和重新编译，也不会影响 BDF 的使用
- **重新生成**: 每次需要重新编译 BDF 时，需要在 vmm 文件夹下执行 clean 操作，并手动删除之前的 BDF 文件

### 1.1 移动 Cpptest Bazel 集成文件（仅需执行一次）

```bash
# 检查集成文件是否已移动
if [ -f /data/cpptest/integration/bazel/WORKSPACE.bazel ]; then
  cd /data/cpptest/integration/bazel
  sudo mv WORKSPACE.bazel BUILD.bazel /data/cpptest/
  echo "Bazel 集成文件已移动到 cpptest 根目录"
else
  echo "集成文件已经移动或不存在"
fi
```

**注意**: 是移动（mv）不是复制（cp），只需执行一次

### 1.2 配置 vmm 项目的 WORKSPACE 文件

编辑 `/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm/WORKSPACE` 文件：

**在文件开头添加**（如果还没有）:
```python
load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

http_archive(
    name = "rules_cc",
    urls = ["https://github.com/bazelbuild/rules_cc/releases/download/0.0.1/rules_cc-0.0.1.tar.gz"],
    sha256 = "4dccbfd22c0def164c8f47458bd50e0c7148f3d92002cdb459c2a96a68498241",
)
```

**在文件末尾添加**:
```python
local_repository(
    name = "cpptest",
    path = "/data/cpptest"
)
```

### 1.3 配置 vmm 根目录的 BUILD.bazel

编辑 `/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm/BUILD.bazel` 文件，在文件开头添加：

```python
load("@rules_cc//cc:defs.bzl", "cc_library")
```

### 1.4 配置 nbl_vmm 的 BUILD.bazel

编辑 `/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm/nbl_vmm/BUILD.bazel` 文件，在文件末尾添加：

```python
load("@cpptest//:integration/bazel/cpptest.bzl", "cpptest_generate_bdf")

targets = ["nbl_vmm"]
cpptest_generate_bdf(
    name = "make_bdf",
    deps = targets,
)
```

---

## 第二步：生成 BDF 文件

### 2.1 设置环境变量

```bash
# 进入 vmm 目录
cd /home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm

# 添加 bazel 工具到 PATH
export PATH=/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/scripts/host-tools:$PATH

# 验证 bazel 可用
bazel --version
```

### 2.2 清理旧文件（如需重新生成）

```bash
# 清理编译产物（可选）
bazel clean

# 删除旧的 BDF 文件
rm -f vmm.bdf
```

### 2.3 执行 BDF 生成命令

```bash
cd /home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm/nbl_vmm

# 生成 BDF 文件
bazel run //nbl_vmm:make_bdf
```

### 2.4 验证生成结果

```bash
cd /home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm
ls -lh vmm.bdf
```

**预期输出**：
```
-rw-r--r-- 1 nebula nebula XXM Date vmm.bdf
```

---

## 第三步：使用命令行运行静态分析

### 3.1 准备工作空间和报告目录

```bash
# 创建必要的目录
mkdir -p /home/nebula/Parasoft/Proj
mkdir -p /home/nebula/Parasoft/report
```

### 3.2 运行静态分析命令

#### 使用 MISRA C 2012 规则
```bash
/data/cpptest/cpptestcli \
  -data "/home/nebula/Parasoft/Proj" \
  -bdf "/home/nebula/grpower/workspace/yocto/src/hypervisor/grt/thyp-sdk/vmm/vmm.bdf" \
  -config "builtin://MISRA C 2012" \
  -report /home/nebula/Parasoft/report/thyp_vmm_misra_2012.html
```

#### 使用自定义配置文件（如果有）
```bash
/data/cpptest/cpptestcli \
  -data "/home/nebula/Parasoft/Proj/vmm" \
  -settings "/home/nebula/Parasoft/properties/vmm.properties" \
  -bdf "/home/nebula/grpower/workspace/yocto/src/hypervisor/grt_mt8676/thyp-sdk/vmm/vmm.bdf" \
  -config "/home/nebula/Parasoft/properties/26262-2025-01-16.properties" \
  -report /home/nebula/Parasoft/report/thyp_vmm_custom.html
```

### 3.3 查看分析报告

```bash
# 查看生成的报告
ls -lh /home/nebula/Parasoft/report/

# 在浏览器中打开 HTML 报告（如果是 GUI 环境）
# 或者复制到本地机器查看
```
