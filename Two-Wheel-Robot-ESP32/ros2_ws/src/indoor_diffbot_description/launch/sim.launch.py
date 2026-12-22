"""Launch the provisional, primitive-based Gazebo model; not a CAD export."""
import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import AppendEnvironmentVariable, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node


def generate_launch_description():
    share = get_package_share_directory('indoor_diffbot_description')
    urdf_path = os.path.join(share, 'urdf', 'provisional_diffbot.urdf')
    with open(urdf_path, 'r', encoding='utf-8') as source:
        description = source.read()
    world_dir = os.path.join(share, 'worlds')
    gazebo_launch = os.path.join(get_package_share_directory('ros_gz_sim'), 'launch', 'gz_sim.launch.py')
    return LaunchDescription([
        AppendEnvironmentVariable('GZ_SIM_RESOURCE_PATH', world_dir),
        IncludeLaunchDescription(PythonLaunchDescriptionSource(gazebo_launch),
                                 launch_arguments={'gz_args': '-r -s diffbot_provisional.sdf'}.items()),
        Node(package='robot_state_publisher', executable='robot_state_publisher',
             parameters=[{'robot_description': description, 'use_sim_time': True}]),
        Node(package='ros_gz_sim', executable='create',
             arguments=['-topic', 'robot_description', '-name', 'diffbot', '-z', '0.03']),
        Node(package='ros_gz_bridge', executable='parameter_bridge', arguments=[
            '/cmd_vel@geometry_msgs/msg/Twist]gz.msgs.Twist',
            '/odom@nav_msgs/msg/Odometry[gz.msgs.Odometry',
            '/joint_states@sensor_msgs/msg/JointState[gz.msgs.Model',
            '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock',
            '/tf@tf2_msgs/msg/TFMessage[gz.msgs.Pose_V',
        ]),
    ])
