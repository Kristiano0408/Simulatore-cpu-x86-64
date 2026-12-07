from PySide6.QtCore import QObject, Signal


class Signals(QObject):

    cache_updated = Signal()  # Signal to indicate that the cache has been updated

    def __init__(self):
        super().__init__()
        