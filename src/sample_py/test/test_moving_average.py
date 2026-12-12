# File: src/sample_py/test/test_moving_average.py
import pytest
from sample_py.moving_average import MovingAverage


def test_single_value_is_returned_as_is():
    average = MovingAverage(3)
    assert average.update(2.0) == pytest.approx(2.0)


def test_average_before_window_is_full():
    average = MovingAverage(3)
    average.update(1.0)
    assert average.update(3.0) == pytest.approx(2.0)


def test_oldest_value_is_dropped():
    average = MovingAverage(2)
    average.update(1.0)
    average.update(3.0)
    assert average.update(5.0) == pytest.approx(4.0)


def test_invalid_window_is_rejected():
    with pytest.raises(ValueError):
        MovingAverage(0)
