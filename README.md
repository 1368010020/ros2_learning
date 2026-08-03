# VSCode ROS2 Workspace Template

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
  * `ArmWarning.msg`：机器人臂告警类型与计数
  * `MoveArm.action`：目标位置（goal）+ 到位结果（result）+ 实时位置反馈（feedback）
* `ros2_learning_cpp`：节点实现
  * `publisher_member_function`：每秒向 `topic` 发布 `std_msgs/String` 消息
  * `subscriber_member_function`：订阅 `topic` 并打印接收到的消息
  * `service_server`：实现一个 `AddTwoInts` 服务
  * `service_client`：周期性调用 `AddTwoInts` 服务并打印结果
  * `robot_arm_node`：生命周期节点（`rclcpp_lifecycle::LifecycleNode`），`configure`/`activate` 之间才发布 `ArmStatus`/`ArmWarning`；手臂只在执行 `MoveArm` action 时才移动，平时保持静止；紧急停止服务/action 在非 `active` 状态下都会拒绝或中止请求
  * `robot_arm_client`：`MoveArm` action 客户端示例，发一个目标位置、打印实时反馈和最终结果
  * `robot_arm_monitor`：订阅 `ArmStatus`/`ArmWarning` 并打印实时日志
* `ros2_learning_description`：URDF/xacro 机器人模型
  * `urdf/robot_arm.urdf.xacro`：两关节（`shoulder_joint`/`elbow_joint`）旋转机械臂，带关节限位、惯量、Gazebo 关节控制器插件
* `ros2_learning_bringup`：launch 文件与参数配置
  * `config/robot_arm_params.yaml`：按节点名配置 `arm_name`/`publish_rate_hz`
  * `launch/learning_launch.py`：同时运行发布者和订阅者节点
  * `launch/service_launch.py`：同时运行服务端和客户端节点
  * `launch/robot_arm_launch.py`：启动两个机器人臂生命周期节点，并自动完成 `configure → activate`
  * `launch/robot_arm_monitor_launch.py`：同上，另外启动监控订阅节点
  * `launch/gazebo_arm_launch.py`：在 Gazebo（无头模式）中仿真机械臂，用真实物理引擎驱动关节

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

在机器人臂示例中，你可以查看状态和告警：

```bash
ros2 topic echo /arm_status
ros2 topic echo /warning
```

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

快速运行脚本：

```bash
./run_demo.sh pubsub
./run_demo.sh service
./run_demo.sh robot_arm
./run_demo.sh gazebo_arm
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
