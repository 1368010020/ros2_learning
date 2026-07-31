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

- 运行机器人臂状态与紧急停止服务示例：

```bash
source install/setup.bash
ros2 run ros2_learning_cpp robot_arm_node --ros-args -p arm_name:=arm1
```

或使用 launch 文件（如果需要同时启动两个机器人臂节点）：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_launch.py
```

查看机器人臂状态和告警：

```bash
ros2 topic echo /arm_status
ros2 topic echo /warning
```

调用紧急停止服务：

```bash
ros2 service call /arm1/emergency_stop example_interfaces/srv/SetBool "{data: true}"
```

快速运行脚本：

```bash
./run_demo.sh pubsub
./run_demo.sh service
./run_demo.sh robot_arm
```

机器人臂示例：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_launch.py
```

机器人臂实时监控示例：

```bash
source install/setup.bash
ros2 launch ros2_learning_bringup robot_arm_monitor_launch.py
```

如果想单独运行一个机器人臂节点：

```bash
source install/setup.bash
ros2 run ros2_learning_cpp robot_arm_node --ros-args -p arm_name:=arm1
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
```

## 后续建议
- 将本文件移动到 `docs/` 并启用自动文档发布（仓库中已有 `docs` workflow 可用）。
- 若需要，我可以把更多练习与带解答的 Lab 加入 `examples/` 子目录并创建简单脚本一键运行。

---
*文件已由仓库维护脚本自动生成为学习参考。*
