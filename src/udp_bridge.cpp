#include <cstdio>
#include <chrono>
#include "motive_ros/udp_bridge.hpp"

using namespace std::chrono_literals;

UDPBridge::UDPBridge() : Node("UDPBridge")
{
  this->publisher_ = this->create_publisher<geometry_msgs::msg::PoseStamped>("/drone/pose", 10);
  this->tf_br_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
  this->server_thread_ = std::make_unique<std::thread>(&UDPBridge::udp_server, this);
}

void UDPBridge::udp_server()
{
  int sockfd;
  float_t buffer[10];
  struct sockaddr_in servaddr, cliaddr;

  // Creating socket file descriptor
  if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
  {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  memset(&cliaddr, 0, sizeof(cliaddr));

  // Filling server information
  servaddr.sin_family = AF_INET; // IPv4
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind the socket with the server address
  if (bind(sockfd, (const struct sockaddr *)&servaddr,
           sizeof(servaddr)) < 0)
  {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  socklen_t len;
  int n;

  len = sizeof(cliaddr); // len is value/result

  while (true)
  {

    n = recvfrom(sockfd, (char *)buffer, MAXLINE,
                 MSG_WAITFORONE, (struct sockaddr *)&cliaddr,
                 &len);
    if (n < MAXLINE)
    {
      printf("Error while reading pose");
      continue;
    }
    rclcpp::Time time = get_clock()->now();
    auto message = geometry_msgs::msg::PoseStamped();
    message.header.stamp = time;
    message.header.frame_id = "/base_link";
    message.pose.position.x = buffer[0];
    message.pose.position.y = buffer[2];
    message.pose.position.z = buffer[1];
    message.pose.orientation.x = buffer[3];
    message.pose.orientation.y = buffer[5];
    message.pose.orientation.z = buffer[4];
    message.pose.orientation.w = buffer[6];
    this->publisher_->publish(message);

    tf.header.stamp = time;
    tf.header.frame_id = "/map";
    tf.child_frame_id = "/base_link";
    tf.transform.translation.x = buffer[0];
    tf.transform.translation.y = buffer[2];
    tf.transform.translation.z = buffer[1];
    tf.transform.rotation.x = buffer[3];
    tf.transform.rotation.y = buffer[5];
    tf.transform.rotation.z = buffer[4];
    tf.transform.rotation.w = buffer[6];
    tf_br_->sendTransform(tf);

    printf("x: %0.5f, y: %0.5f, z: %0.5f, yaw: %0.5f, pitch: %0.5f, roll: %0.5f\n", buffer[0], buffer[1], buffer[2], buffer[7], buffer[8], buffer[9]);
  }
}

void UDPBridge::publish_cb()
{
  this->tf.header.stamp = this->get_clock()->now();
  this->tf_br_->sendTransform(tf);
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<UDPBridge>());
  rclcpp::shutdown();
  return 0;
}
