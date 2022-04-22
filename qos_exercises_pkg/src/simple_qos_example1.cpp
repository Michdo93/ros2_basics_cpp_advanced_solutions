#include <std_msgs/msg/string.hpp>
#include <rclcpp/rclcpp.hpp>

class SubscriberDDS : public rclcpp::Node {
public:
  SubscriberDDS(std::string topic_name) : Node("simple_subscriber") {

    subscription_ = this->create_subscription<std_msgs::msg::String>(
        topic_name, 10,
        std::bind(&SubscriberDDS::topic_callback, this,
                  std::placeholders::_1));
  }

private:
  void topic_callback(const std_msgs::msg::String::SharedPtr msg) {
    RCLCPP_INFO(this->get_logger(), "String Message=['%s']",
                msg->data.c_str());
  }
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;

    int id = 0;
    int id_next = -1;
    int lost_messages_counter = 0;
};

int main(int argc, char *argv[]) {
  // Some initialization.
  rclcpp::init(argc, argv);

  // Instantiate a node.
  std::string topic_name_in = "/dds_test";
  std::shared_ptr<SubscriberDDS> node =
      std::make_shared<SubscriberDDS>(topic_name_in);


  // Start and spin executor SingleThreadded
  rclcpp::spin(node);

  // Shutdown and exit.
  rclcpp::shutdown();
  return 0;
}