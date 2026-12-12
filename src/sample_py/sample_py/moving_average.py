# File: src/sample_py/sample_py/moving_average.py
from collections import deque


class MovingAverage:

    def __init__(self, window):
        if window < 1:
            raise ValueError('window must be 1 or greater')
        self._values = deque(maxlen=window)

    def update(self, value):
        self._values.append(float(value))
        return sum(self._values) / len(self._values)
