# VSCode ROS2 Workspace Template

[![ROS](https://github.com/1368010020/ros2_learning/actions/workflows/ros.yaml/badge.svg)](https://github.com/1368010020/ros2_learning/actions/workflows/ros.yaml)

This template will get you set up using ROS2 with VSCode as your IDE.

See [how I develop with vscode and ros2](https://www.allisonthackston.com/articles/vscode_docker_ros2.html) for a more in-depth look on how to use this workspace.

## Features

### Style

ROS2-approved formatters are included in the IDE.  

* **c++** uncrustify; config from `ament_uncrustify`
* **python** autopep8; vscode settings consistent with the [style guide](https://docs.ros.org/en/jazzy/The-ROS2-Project/Contributing/Code-Style-Language-Versions.html)

### Tasks

There are many pre-defined tasks, see [`.vscode/tasks.json`](.vscode/tasks.json) for a complete listing.  Feel free to adjust them to suit your needs.  

Take a look at [how I develop using tasks](https://www.allisonthackston.com/articles/vscode_tasks.html) for an idea on how I use tasks in my development.

### Debugging

This template sets up debugging for python files, gdb for cpp programs and ROS launch files.  See [`.vscode/launch.json`](.vscode/launch.json) for configuration details.

### Continuous Integration

The template also comes with basic continuous integration set up. See [`.github/workflows/ros.yaml`](/.github/workflows/ros.yaml).

To remove a linter just delete it's name from this line:

```yaml
      matrix:
          linter: [cppcheck, cpplint, uncrustify, lint_cmake, xmllint, flake8, pep257]
```

## How to use this template

### Prerequisites

You should already have Docker and VSCode with the remote containers plugin installed on your system.

* [docker](https://docs.docker.com/engine/install/)
* [vscode](https://code.visualstudio.com/)
* [vscode remote containers plugin](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers)

#### NVidia support

To make nvidia driver and opengl available in docker, follow the installation instructions for docker-nvidia.
They include the steps in docker and add the additional gpu layer.

* [docker-nvidia (includes docker install and additional installation for NVidia GPU accelerated hosts)](https://docs.nvidia.com/datacenter/cloud-native/container-toolkit/install-guide.html#docker)

### Get the template

Click on "use this template"

![template_use](https://user-images.githubusercontent.com/6098197/91331899-43f23b80-e780-11ea-92c8-b4665ce126f1.png)

### Create your repository

On the next dialog, name the repository you would like to start and decide if you want all of the branches, or the default branch.

> [!IMPORTANT]
> 
> The new default branch supports any version of ROS by setting the appropriate version you want in the 'FROM' line in `.devcontainer/Dockerfile`
>
> By default, this is set to `osrf/ros:jazzy-desktop-full`

![template_new](https://user-images.githubusercontent.com/6098197/91332035-713ee980-e780-11ea-81d3-13b170f568b0.png)

Github will then create a new repository with the contents of this one in your account.  It grabs the latest changes as "initial commit".

### Clone your repo

Now you can clone your repo as normal

![template_download](https://user-images.githubusercontent.com/6098197/91332342-e4e0f680-e780-11ea-9525-49b0afa0e4bb.png)

### Open it in vscode

Now that you've cloned your repo onto your computer, you can open it in VSCode (File->Open Folder).

When you open it for the first time, you should see a little popup that asks you if you would like to open it in a container.  Say yes!

![template_vscode](https://user-images.githubusercontent.com/6098197/91332551-36898100-e781-11ea-9080-729964373719.png)

If you don't see the pop-up, click on the little green square in the bottom left corner, which should bring up the container dialog

![template_vscode_bottom](https://user-images.githubusercontent.com/6098197/91332638-5d47b780-e781-11ea-9fb6-4d134dbfc464.png)

In the dialog, select "Remote Containers: Reopen in container"

VSCode will build the dockerfile inside of `.devcontainer` for you.  If you open a terminal inside VSCode (Terminal->New Terminal), you should see that your username has been changed to `ros`, and the bottom left green corner should say "Dev Container"

![template_container](https://user-images.githubusercontent.com/6098197/91332895-adbf1500-e781-11ea-8afc-7a22a5340d4a.png)

### Update the template with your code

1. Specify the repositories you want to include in your workspace in `src/ros2.repos` or delete `src/ros2.repos` and develop directly within the workspace.
2. If you are using a `ros2.repos` file, import the contents `Terminal->Run Task..->import from workspace file`
3. Install dependencies `Terminal->Run Task..->install dependencies`
4. (optional) Adjust scripts to your liking.  These scripts are used both within tasks and CI.
   * `setup.sh` The setup commands for your code.  Default to import workspace and install dependencies.
   * `build.sh` The build commands for your code.  Default to `--merge-install` and `--symlink-install`
   * `test.sh` The test commands for your code.
5. Develop!

## ROS2 学习示例

本工作区已经拆分成四个 ROS2 包，模拟真实工程中常见的分包方式：

* `ros2_learning_interfaces`：自定义消息/动作定义
  * `ArmStatus.msg`：机器人臂位置/负载/停止状态
  * `MoveArm.action`：目标位置（goal）+ 到位结果（result）+ 实时位置反馈（feedback）
* `ros2_learning_cpp`：节点实现
  * `publisher_member_function`：每秒向 `topic` 发布 `std_msgs/String` 消息
  * `subscriber_member_function`：订阅 `topic` 并打印接收到的消息
  * `service_server`：实现一个 `AddTwoInts` 服务
  * `service_client`：周期性调用 `AddTwoInts` 服务并打印结果
  * `robot_arm_node`：生命周期节点（`rclcpp_lifecycle::LifecycleNode`），`configure`/`activate` 之间才发布 `ArmStatus` 并通过 `diagnostic_updater` 上报标准 `/diagnostics`；手臂只在执行 `MoveArm` action 时才移动，平时保持静止；紧急停止服务/action 在非 `active` 状态下都会拒绝或中止请求
  * `robot_arm_client`：`MoveArm` action 客户端示例，发一个目标位置、打印实时反馈和最终结果
  * `robot_arm_monitor`：订阅 `ArmStatus` 和标准 `/diagnostics` 并打印实时日志
  * `robot_arm_node`/`robot_arm_monitor` 同时也编译成 `rclcpp_components` 插件（`robot_arm_node_component`/`robot_arm_monitor_component`），可以作为组件被动态加载进同一个进程，见下方"为什么需要组件化"
* `ros2_learning_description`：URDF/xacro 机器人模型
  * `urdf/robot_arm.urdf.xacro`：两关节（`shoulder_joint`/`elbow_joint`）旋转机械臂，带关节限位、惯量、Gazebo 关节控制器插件
* `ros2_learning_bringup`：launch 文件与参数配置
  * `config/robot_arm_params.yaml`：按节点名配置 `arm_name`/`publish_rate_hz`
  * `launch/learning_launch.py`：同时运行发布者和订阅者节点
  * `launch/service_launch.py`：同时运行服务端和客户端节点
  * `launch/robot_arm_launch.py`：启动两个机器人臂生命周期节点，并自动完成 `configure → activate`
  * `launch/robot_arm_monitor_launch.py`：同上，另外启动监控订阅节点
  * `launch/gazebo_arm_launch.py`：在 Gazebo（无头模式）中仿真机械臂，用真实物理引擎驱动关节
  * `launch/robot_arm_composed_launch.py`：把 `robot_arm_node` 和 `robot_arm_monitor` 作为组件加载进同一个 `component_container` 进程

## 设计决策

这些不是"为了用而用"的技术堆砌，每一项都是在解决一个具体问题时做的取舍，记录下来方便回顾，也方便别人理解这个项目的工程思路。

**为什么拆成四个包，而不是一个包装完**

`ros2_learning_interfaces`（消息/动作定义）→ `ros2_learning_cpp`（节点逻辑）→ `ros2_learning_bringup`（launch/参数），依赖方向单向递增；`ros2_learning_description`（URDF 模型）独立于这条链，只被 Gazebo 的 launch 用到。这么拆的好处是**改动影响范围可控**：改一个节点的实现细节不需要碰 launch 文件；换一套仿真模型不需要碰任何节点代码。这是 Nav2、MoveIt2 这类真实 ROS2 项目通用的分层方式，不是本项目独创。

**为什么 `robot_arm_node` 是生命周期节点，而不是普通 `Node`**

普通节点一创建就开始工作，没有"准备好了但还没启动"这个中间状态。真实机械臂在正式运行前，往往需要先完成参数加载、硬件握手等准备工作，这中间如果出错，不应该让节点带着错误状态继续跑。`rclcpp_lifecycle::LifecycleNode` 把"构造 → 配置 → 激活 → 停用 → 清理"拆成显式状态机，每一步都可以失败并被上层感知，比"构造函数里做完所有事、出错就抛异常"更贴近真实机器人系统的容错要求。

**为什么"移动机械臂"用 Action，而不是 Service**

Service 是一问一答，调用方发出请求后**只能等待，中途看不到进度，也无法中止**。移动机械臂这类任务通常持续几秒到几十秒，如果用 Service 实现，客户端在这几秒里完全是黑盒等待。Action 在请求/响应之外多了**持续反馈**（`current_position` 实时上报）和**主动取消**两个能力，这正是"长耗时、可监控、可中断"的任务应该用的通信方式——`MoveArm` 的实现里紧急停止能中止一个正在执行的 goal，就是利用了 Action 这个特性。

**为什么状态用自定义消息（`ArmStatus`），而不是拼字符串塞进 `std_msgs/String`**

项目早期版本确实是拼字符串（`"arm1: position=10, load=12"`），订阅方需要自己解析字符串才能拿到数值，这既容易出 bug（格式对不上就解析失败），也没有类型检查（编译期发现不了字段名拼错）。改成自定义 `.msg` 后，字段是强类型的，`ArmStatus.msg` 就是订阅双方唯一需要对齐的"契约"，这是 ROS2 消息系统本来的设计意图。

**为什么告警用标准 `/diagnostics`，而不是自定义 `ArmWarning` 话题**

项目里曾经有一版自定义的 `ArmWarning.msg` + `/warning` 话题，专门发"低裕度""紧急停止"这类告警事件。问题是——这类"节点当前健康状态"的信息，ROS2 生态里已经有标准答案：`diagnostic_updater` 库 + `/diagnostics`（`diagnostic_msgs/DiagnosticArray`）话题，好处是**下游可以直接用现成工具消费**（比如 `rqt_robot_monitor`、`diagnostic_aggregator`），不需要专门写一个解析 `ArmWarning` 的订阅节点。自定义消息适合"这是我这个项目独有的业务数据"（比如 `ArmStatus` 里的 `position`/`load`），但"健康状态好不好"这种通用需求应该复用生态标准，而不是重新发明——`ArmWarning` 现在已经删除，`robot_arm_node` 改成注册一个 `diagnostic_updater::Updater` 任务，按位置/紧急停止状态上报 `OK`/`WARN`/`ERROR` 三级。

**为什么需要组件化（Composable Nodes）**

`robot_arm_node` 和 `robot_arm_monitor` 默认各自跑在独立进程里，它们之间通过 `/arm_status`、`/diagnostics` 话题通信要经过 DDS 完整的序列化/发布/网络层/反序列化流程——即便两个进程实际跑在同一台机器上，甚至同一个 CPU 核心上。`rclcpp_components` 把节点类编译成动态库（pluginlib 插件）而不是可执行文件，运行时可以按需加载进一个共享的 `component_container` 进程；如果再开启 `use_intra_process_comms`，同进程内节点之间发消息就退化成传一个 `shared_ptr`，跳过序列化和 DDS 网络层。这对本项目这种轻量消息没有明显性能差别，但在真实机器人系统里（比如高频点云、图像话题在感知 pipeline 的多个节点间传递）是标准的降延迟手段——Nav2、Autoware 等项目大量使用这一模式。`ros2_learning_cpp/CMakeLists.txt` 里把这两个节点同时编译成`_component`共享库和独立可执行文件两种目标，`ros2 run`（独立进程）和组合进容器（`robot_arm_composed_launch.py`）两种用法都能用，互不冲突。

**为什么修 CI 比继续加新功能优先级更高**

这个模板本身自带一套 CI（`.github/workflows/ros.yaml`）：一个 build+test job，加一个跑 7 种 `ament_*` linter（`cpplint`/`uncrustify`/`cppcheck`/`lint_cmake`/`xmllint`/`flake8`/`pep257`）的 matrix job。但从 2026-07-31 第一次真正的功能提交起，`ament_cpplint`（所有 C++ 源文件都缺版权头）和 `ament_uncrustify`（两处历史代码格式跟工程配置的 uncrustify 风格不一致）就一直是红的，只是因为本地开发时只零散跑过某几个 linter，没有对照 CI 实际跑的 7 个全跑一遍，所以没发现。给作品集项目挂一个长期失败的 CI 徽章，比干脆没有 CI 还要减分——它相当于在告诉审阅者"这个人没有看过自己的 CI 结果"。修复方式：给全部 C++ 源文件/头文件补上 Apache-2.0 版权头（与 `package.xml` 里声明的 license 一致），并按 `ament_uncrustify` 给出的 diff 调整两处历史代码的换行格式；不引入任何行为变化。

**测试策略：为什么分成 `gtest` 单测和 `launch_testing` 集成测试两层**

机械臂"怎么一步步逼近目标位置"这段计算逻辑，本质是纯数学（给定当前位置和目标位置，算下一步该到哪），跟 ROS2 通信毫无关系，所以把它抽成一个不依赖 `rclcpp` 的纯函数（`arm_motion.hpp`），用 `gtest` 单独测——几毫秒跑完，覆盖边界情况（防止超调、精确到达）。但光测这段逻辑不能证明"节点真的能跑起来、Action 真的能被外部调用"，所以另外写了 `launch_testing` 集成测试：真实启动 `robot_arm_node`、走完生命周期状态机、用 `rclpy` 发一个真实的 `MoveArm` goal、断言最终结果——这一层测的是"这些部件拼起来到底通不通"，是单测覆盖不到的。两层测试各自负责不同粒度的正确性，而不是互相重复。

运行测试：

```bash
colcon test --merge-install --packages-select ros2_learning_cpp
colcon test-result --all --verbose
```

运行示例：

```bash
./setup.sh
./build.sh
source install/setup.bash
ros2 run ros2_learning_cpp publisher_member_function
ros2 run ros2_learning_cpp subscriber_member_function
# 或者使用 launch
ros2 launch ros2_learning_bringup learning_launch.py
```

服务示例：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup service_launch.py
```

机器人臂示例（`robot_arm_node` 是生命周期节点，独立运行时需要手动驱动状态机）：

```bash
source install/setup.bash
ros2 run ros2_learning_cpp robot_arm_node --ros-args -p arm_name:=arm1 -r __node:=robot_arm_1 &
ros2 lifecycle set /robot_arm_1 configure
ros2 lifecycle set /robot_arm_1 activate
```

或者使用 launch 文件，自动完成两个机器人臂节点的 `configure → activate`：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_launch.py
```

在机器人臂示例中，你可以查看状态和标准诊断信息：

```bash
ros2 topic echo /arm_status
ros2 topic echo /diagnostics
```

`/diagnostics` 的 `level` 字段会随手臂状态自动在 `OK`/`WARN`/`ERROR` 之间变化：手臂静止在 0 时因为在低裕度区间会显示 `WARN`，移动到中间位置后变回 `OK`，触发紧急停止后变成 `ERROR`。

手臂平时静止不动（`position` 保持 0），只有收到 `MoveArm` action 目标时才会移动。用附带的客户端节点发一个目标位置，观察实时反馈：

```bash
ros2 run ros2_learning_cpp robot_arm_client arm1 60
```

也可以不写代码，直接用 `ros2 action` 命令行工具发送同一个 action（两者等价，CLI 更适合临时调试）：

```bash
ros2 action send_goal /arm1/move_arm ros2_learning_interfaces/action/MoveArm "{target_position: 60}" --feedback
```

发送紧急停止请求（会让当前正在执行的 `MoveArm` goal 立即中止，`success: false`）：

```bash
ros2 service call /arm1/emergency_stop example_interfaces/srv/SetBool "{data: true}"
```

组件化示例（`robot_arm_node` + `robot_arm_monitor` 作为组件加载进同一个进程，而不是各自独立运行）：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_composed_launch.py &
ros2 lifecycle set /robot_arm_1 configure
ros2 lifecycle set /robot_arm_1 activate
ros2 component list
```

`ros2 component list` 会显示 `/robot_arm_1` 和 `/robot_arm_monitor` 都挂在同一个 `/robot_arm_container` 进程下——这就是组件化和普通 `ros2 launch`（各自独立进程）的直观区别。生命周期节点被组合进容器后不再触发 `OnProcessStart` 这类"进程启动"事件，所以这里改成手动驱动状态机，而不是像 `robot_arm_launch.py` 那样自动 `configure → activate`。

快速运行脚本：

```bash
./run_demo.sh pubsub
./run_demo.sh service
./run_demo.sh robot_arm
./run_demo.sh gazebo_arm
./run_demo.sh robot_arm_composed
```

Gazebo 仿真示例（无头模式，容器/Codespaces 里没有显示器，只能通过话题观察，看不到 3D 画面）：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup gazebo_arm_launch.py
```

在另一个终端里查看关节状态、下达位置指令：

```bash
ros2 topic echo /joint_states
ros2 topic pub --once /shoulder_joint/cmd_pos std_msgs/msg/Float64 "{data: 0.8}"
ros2 topic pub --once /elbow_joint/cmd_pos std_msgs/msg/Float64 "{data: -0.5}"
```

`/joint_states` 里的 `position`/`velocity` 会随着真实物理引擎（重力、惯量、阻尼、关节限位）逐渐收敛到目标值——这是真实仿真反馈，不是脚本生成的假数据。

## FAQ

### XAuthority

If you see the error:

```text
Authorization required, but no authorization protocol specified Unable to open display: :0 Authorization required, but no authorization protocol specified
```

You may need to update the UID/GID to match yours.  In `.devcontainer/devcontainer.json` update the lines that are marked `Change to match your UID` and `Change to match your GID`

.devcontainer/devcontainer.json

```jsonc
 "build": {
  "args": {
   ...
   // "USERNAME": "ros",
   // "USER_UID": "1000", //Change to match your UID
   // "USER_GID": "1000" // Change to match your GID
  },
 },
 ...
 "runArgs": [
  ...
  "--volume=/run/user/1000:/run/user/1000", // Change 1000 to match your UID
  ...
 ],
```

### XDisplay

If you see the error:

```text
Couldn't open X display in GLXGLSupport::getGLDisplay at ./.obj-x86_64-linux-gnu/ogre_vendor-prefix/src/ogre_vendor/RenderSystems/GLSupport/src/GLX/OgreGLXGLSupport.cpp
```

You need to remove or comment out the wayland options

```jsonc
 "runArgs": [
  ...
  // Wayland host
  //"--volume=/mnt/wslg:/mnt/wslg",
  // "--volume=/run/user/1000:/run/user/1000",
  // uncomment to use intel iGPU
  // "--device=/dev/dri"
  ...
 ],
 ...
  "containerEnv": {
  ...
  // For Wayland
  // "WAYLAND_DISPLAY": "${localEnv:WAYLAND_DISPLAY}",
  // "XDG_RUNTIME_DIR": "${localEnv:XDG_RUNTIME_DIR}",
  // "QT_QPA_PLATFORM": "wayland", // Force Wayland
  ...
 },
```

### WSL2

#### The gui doesn't show up

This is likely because the DISPLAY environment variable is not getting set properly.

1. Find out what your DISPLAY variable should be

      In your WSL2 Ubuntu instance

      ```bash
      echo $DISPLAY
      ```

2. Copy that value into the `.devcontainer/devcontainer.json` file

      ```jsonc
      "containerEnv": {
        "DISPLAY": ":0",
      }
      ```

#### I want to use vGPU

If you want to access the vGPU through WSL2, you'll need to add additional components to the `.devcontainer/devcontainer.json` file in accordance to [these directions](https://github.com/microsoft/wslg/blob/main/samples/container/Containers.md)

```jsonc
 "runArgs": [
  "--network=host",
  "--cap-add=SYS_PTRACE",
  "--security-opt=seccomp:unconfined",
  "--security-opt=apparmor:unconfined",
  "--volume=/tmp/.X11-unix:/tmp/.X11-unix",
  "--volume=/mnt/wslg:/mnt/wslg",
  "--volume=/usr/lib/wsl:/usr/lib/wsl",
  "--device=/dev/dxg",
  "--gpus=all"
 ],
 "containerEnv": {
  "DISPLAY": "${localEnv:DISPLAY}", // Needed for GUI try ":0" for windows
  "WAYLAND_DISPLAY": "${localEnv:WAYLAND_DISPLAY}",
  "XDG_RUNTIME_DIR": "${localEnv:XDG_RUNTIME_DIR}",
  "PULSE_SERVER": "${localEnv:PULSE_SERVER}",
  "LD_LIBRARY_PATH": "/usr/lib/wsl/lib",
  "LIBGL_ALWAYS_SOFTWARE": "1" // Needed for software rendering of opengl
 },
```

### Repos are not showing up in VS Code source control

This is likely because vscode doesn't necessarily know about other repositories unless you've added them directly.

```text
File->Add Folder To Workspace
```

![Screenshot-26](https://github.com/athackst/vscode_ros2_workspace/assets/6098197/d8711320-2c16-463b-9d67-5bd9314acc7f)

Or you've added them as a git submodule.

![Screenshot-27](https://github.com/athackst/vscode_ros2_workspace/assets/6098197/8ebc9aac-9d70-4b53-aa52-9b5b108dc935)

To add all of the repos in your *.repos file, run the script

```bash
python3 .devcontainer/repos_to_submodules.py
```

or run the task titled `add submodules from .repos`

### Error handling for GPU acceleration

#### Docker image cannot be built:

The dockerfile can be built but using devcontainer.json results in error messages like "docker container cannot connect to device [[gpu]]" means docker itself is installed, but not the above mentioned nvidia part.

Solution is, to follow the guide and the test with nvidia-smi as indicated here:

- [docker-nvidia(for GPU acceleration on Nvidia GPU hosts)](https://docs.nvidia.com/datacenter/cloud-native/container-toolkit/install-guide.html#docker)

#### Programs in Docker cannot access GPU

Error messages that show lacking GPU acceleration (in docker terminal)

```bash
sudo apt-get update   && sudo apt-get install -y -qq glmark2   && glmark2
```

results in:

```bash
   libGL error: No matching fbConfigs or visuals found
   libGL error: failed to load driver: swrast
      X Error of failed request:  GLXBadContext
   Major opcode of failed request:  151 (GLX)
   Minor opcode of failed request:  6 (X_GLXIsDirect)
   Serial number of failed request:  48
   Current serial number in output stream:  47
```

Solution is, to follow the guide and the test with nvidia-smi as indicated here: 
[docker-nvidia(for GPU acceleration on Nvidia GPU hosts)](https://docs.nvidia.com/datacenter/cloud-native/container-toolkit/install-guide.html#docker)

#### more information

https://wiki.ros.org/docker/Tutorials/GUI
https://medium.com/@benjamin.botto/opengl-and-cuda-applications-in-docker-af0eece000f1
https://docs.nvidia.com/datacenter/cloud-native/container-toolkit/install-guide.html#docker
