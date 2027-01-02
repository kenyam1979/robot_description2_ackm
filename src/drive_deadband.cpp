#include <cmath>
#include <memory>
#include <string>

#include <gz/common/Console.hh>
#include <gz/msgs/twist.pb.h>
#include <gz/plugin/Register.hh>
#include <gz/sim/System.hh>
#include <gz/transport/Node.hh>

namespace tt02
{
class DriveDeadband : public gz::sim::System, public gz::sim::ISystemConfigure
{
public:
  void Configure(
    const gz::sim::Entity &, const std::shared_ptr<const sdf::Element> & sdf,
    gz::sim::EntityComponentManager &, gz::sim::EventManager &) override
  {
    threshold_ = sdf->Get<double>("deadband_linear_velocity", 0.10).first;
    const auto input = sdf->Get<std::string>("input_topic", "/cmd_vel").first;
    const auto output =
      sdf->Get<std::string>("output_topic", "/model/tt02/cmd_vel_drive").first;
    if (!std::isfinite(threshold_) || threshold_ < 0.0 || input == output) {
      gzerr << "TT02 drive deadband: invalid threshold or identical topics\n";
      return;
    }

    publisher_ = node_.Advertise<gz::msgs::Twist>(output);
    if (!publisher_ || !node_.Subscribe(input, &DriveDeadband::OnCommand, this)) {
      gzerr << "TT02 drive deadband: could not connect command topics\n";
    }
  }

private:
  void OnCommand(const gz::msgs::Twist & command)
  {
    const double speed = command.linear().x();
    if (!std::isfinite(speed) || !std::isfinite(command.angular().z()) ||
      speed == 0.0 || std::abs(speed) < threshold_)
    {
      publisher_.Publish(gz::msgs::Twist{});
      return;
    }
    publisher_.Publish(command);
  }

  double threshold_{0.10};
  gz::transport::Node::Publisher publisher_;
  gz::transport::Node node_;
};
}  // namespace tt02

GZ_ADD_PLUGIN(tt02::DriveDeadband, gz::sim::System, gz::sim::ISystemConfigure)
