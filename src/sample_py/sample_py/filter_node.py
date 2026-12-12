# File: src/sample_py/sample_py/filter_node.py
import rclpy
from rclpy.node import Node
from sample_py.moving_average import MovingAverage
from std_msgs.msg import Float64


class FilterNode(Node):

    def __init__(self):
        super().__init__('filter_node')
        self.declare_parameter('window', 5)
        window = self.get_parameter('window').get_parameter_value().integer_value
        self._average = MovingAverage(window)
        self._publisher = self.create_publisher(Float64, 'sensor/filtered', 10)
        self._subscription = self.create_subscription(
            Float64, 'sensor/raw', self._on_sample, 10)

    def _on_sample(self, message):
        filtered = Float64()
        filtered.data = self._average.update(message.data)
        self._publisher.publish(filtered)


def main(args=None):
    rclpy.init(args=args)
    node = FilterNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
