# ROS2 学习资源（C++ 版）

此文件为你当前工程的快速上手指南与学习资源，侧重 C++ 与在本仓库中运行示例程序。

## 快速前提
- 已安装并使用本仓库自带的 devcontainer（或在支持的 ROS2 环境中）。
- 已构建工程：`./build.sh`（会调用 `colcon build`）。
- 在 Codespace/容器中使用下面命令来加载本地安装：

```bash
source install/setup.bash
```

## 构建与运行（示例）

- 构建（在仓库根目录）：

```bash
./build.sh
```

- 运行发布者节点：

```bash
source install/setup.bash
ros2 run ros2_learning_cpp publisher_member_function
```

- 运行订阅者节点：

```bash
source install/setup.bash
ros2 run ros2_learning_cpp subscriber_member_function
```

- 运行服务端/客户端示例：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup service_launch.py
```

- `robot_arm_node` 是一个**生命周期节点**（`rclcpp_lifecycle::LifecycleNode`），单独 `ros2 run` 启动后默认停在 `unconfigured` 状态，不会发布任何数据，需要手动驱动状态机：

```bash
source install/setup.bash
ros2 run ros2_learning_cpp robot_arm_node --ros-args -p arm_name:=arm1 -r __node:=robot_arm_1 &
ros2 lifecycle set /robot_arm_1 configure
ros2 lifecycle set /robot_arm_1 activate
ros2 lifecycle get /robot_arm_1
```

也可以随时把它降级观察行为差异：

```bash
ros2 lifecycle set /robot_arm_1 deactivate   # 停止发布，但保留已创建的资源
ros2 lifecycle set /robot_arm_1 activate     # 重新开始发布
ros2 lifecycle set /robot_arm_1 cleanup      # 释放发布者/服务，回到 unconfigured
```

使用 launch 文件会自动完成 `configure → activate`（同时启动两个机器人臂节点，并从 `config/robot_arm_params.yaml` 加载各自的 `arm_name`/`publish_rate_hz` 参数）：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_launch.py
```

查看机器人臂状态和标准诊断信息：

```bash
ros2 topic echo /arm_status
ros2 topic echo /diagnostics
```

查看/修改运行时参数：

```bash
ros2 param get /robot_arm_2 publish_rate_hz
ros2 param list /robot_arm_1
```

手臂平时静止不动（`position` 保持 0），只有收到 `MoveArm` action 目标才会移动。用附带的动作客户端节点发一个目标位置，观察实时反馈：

```bash
ros2 run ros2_learning_cpp robot_arm_client arm1 60
```

也可以用命令行工具直接发同一个 action（不用写代码，适合临时调试）：

```bash
ros2 action send_goal /arm1/move_arm ros2_learning_interfaces/action/MoveArm "{target_position: 60}" --feedback
```

调用紧急停止服务（节点必须处于 `active` 状态，否则会返回 `success: false`；如果正好有 `MoveArm` goal 在执行，会被立即中止）：

```bash
ros2 service call /arm1/emergency_stop example_interfaces/srv/SetBool "{data: true}"
```

机器人臂实时监控示例（额外启动订阅 `ArmStatus` 和 `/diagnostics` 的监控节点）：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_monitor_launch.py
```

Gazebo 物理仿真示例（无头模式，用真实物理引擎驱动 `ros2_learning_description` 里定义的两关节机械臂——这套仿真手臂和上面 `robot_arm_node` 的软件仿真是两回事，互不依赖）：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup gazebo_arm_launch.py
```

另开一个终端观察/操作：

```bash
ros2 topic echo /joint_states
ros2 topic pub --once /shoulder_joint/cmd_pos std_msgs/msg/Float64 "{data: 0.8}"
ros2 topic pub --once /elbow_joint/cmd_pos std_msgs/msg/Float64 "{data: -0.5}"
```

关节会在重力、惯量、阻尼、`<limit>` 关节限位的共同作用下逐渐逼近目标角度——这一步和 `robot_arm_node` demo 的本质区别：这里的 `position`/`velocity` 数值来自真实物理求解，不是代码里手写的模拟公式。

组件化（Composable Nodes）示例——把 `robot_arm_node` 和 `robot_arm_monitor` 作为动态加载的组件放进同一个进程，而不是各自 `ros2 run` 成两个独立进程：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_composed_launch.py &
ros2 lifecycle set /robot_arm_1 configure
ros2 lifecycle set /robot_arm_1 activate
```

用 `ros2 component list` 看两个节点是不是真的挂在同一个容器进程下：

```bash
ros2 component list
# /robot_arm_container
#   1  /robot_arm_1
#   2  /robot_arm_monitor
```

注意这里的 `configure`/`activate` 是手动敲的，不像 `robot_arm_launch.py` 那样自动完成——组件是被加载进已经在跑的容器进程，没有"进程启动"这个事件可以挂 launch 里的自动状态机钩子。

快速运行脚本：

```bash
./run_demo.sh pubsub
./run_demo.sh service
./run_demo.sh robot_arm
./run_demo.sh robot_arm_monitor
./run_demo.sh gazebo_arm
./run_demo.sh robot_arm_composed
```

## 推荐学习资料

- 官方入门教程（英文）：https://docs.ros.org/en/jazzy/Tutorials.html
- C++ 快速入门（官方）：https://docs.ros.org/en/jazzy/Tutorials/Beginner-Client-Libraries/Cpp.html
- ROS2 教程集合（中文/社区翻译，可能不同步）：https://index.ros.org/doc/ros2/Tutorials/
- 示例与样板（理解 `ament_cmake`、`CMakeLists.txt` 与 `package.xml`）：阅读仓库中 `src/ros2_learning_cpp` 下的源文件。

## 建议练习

1. 修改发布消息内容，观察订阅器输出变化。  
2. 增加一个新的话题并写一个新的订阅/发布对。  
3. 把发布频率改高/改低，观察丢包与延迟。  
4. 尝试使用 `ros2 topic echo /topic` 与 `ros2 topic hz /topic` 辅助调试。
5. 给 `robot_arm_client` 加一个取消功能（`client_->async_cancel_goal()`），试着在移动过程中取消一个 `MoveArm` goal。

## 常见命令小集合

```bash
# 列出包的可执行文件
ros2 pkg executables ros2_learning_cpp

# 列出当前话题
ros2 topic list

# 打印话题消息
ros2 topic echo /topic

# 查看系统节点
ros2 node list

# 列出当前 action
ros2 action list -t
```

## 后续建议
- 将本文件移动到 `docs/` 并启用自动文档发布（仓库中已有 `docs` workflow 可用）。
- 若需要，我可以把更多练习与带解答的 Lab 加入 `examples/` 子目录并创建简单脚本一键运行。

---
*文件已由仓库维护脚本自动生成为学习参考。*
