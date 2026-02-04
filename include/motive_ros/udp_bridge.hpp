#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "thread"
#include <bits/stdc++.h> 
#include <stdlib.h> 
#include <unistd.h> 
#include <string.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <arpa/inet.h> 
#include <netinet/in.h> 
  
#define PORT     4020 
#define MAXLINE sizeof(float_t)*10

class UDPBridge : public rclcpp::Node{
    public:
    explicit UDPBridge();
    

    private:
        rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
        std::unique_ptr<std::thread> server_thread_;
        geometry_msgs::msg::TransformStamped tf;
        std::shared_ptr<tf2_ros::TransformBroadcaster> tf_br_;
        void udp_server();
        void publish_cb();
};