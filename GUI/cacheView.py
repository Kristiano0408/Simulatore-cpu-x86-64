from PySide6.QtWidgets import QMainWindow, QWidget, QVBoxLayout, QTabWidget, QPlainTextEdit
from dataclasses import dataclass
from simulator import CacheManager, CacheLevel, CacheLevelType


@dataclass
class CacheLevelInfo:
    level_type: CacheLevelType
    n_sets: int
    associativity: int

class CacheWidget(QWidget):
    def __init__(self, cache_level_info: CacheLevelInfo, parent=None):
        super().__init__(parent)
        self.cache_level_info = cache_level_info
        self.layout = QVBoxLayout(self)
        self.data_text = QPlainTextEdit(self)
        self.data_text.setReadOnly(True)
        self.layout.addWidget(self.data_text)

    def updateCacheData(self, sets):
        self.data_text.clear()
        i = 0
        for set in sets:
            self.data_text.appendPlainText(f"Set {set.setIndex}:")
            for line in set.lines:
                line_data =[hex(byte) for byte in line.data]
                self.data_text.appendPlainText(f"  Line {i}: Valid={line.valid}, Dirty={line.dirty}, Tag={line.tag}, Data={line_data}")
                i += 1
            self.data_text.appendPlainText("")  # Add an empty line between sets


class CacheView(QMainWindow):
    def __init__(self, parent):
        super().__init__(parent)
        self.parent = parent
        self.cache: CacheManager = parent.cache
        self.L1D_cache: CacheLevel = self.cache.getL1DCache()
        self.L1I_cache: CacheLevel = self.cache.getL1ICache()
        self.L2_cache: CacheLevel = self.cache.getL2Cache()
        self.L3_cache: CacheLevel = self.cache.getL3Cache()

        self.setWindowTitle("Cache View")
        self.setGeometry(100, 100, 600, 400)

        self.main_widget = QWidget(self)
        self.setCentralWidget(self.main_widget)
        self.layout = QVBoxLayout(self.main_widget)
                
        
        self.tab_widget = QTabWidget(self.main_widget)

      
        l1d_info = CacheLevelInfo(CacheLevelType.L1D, self.L1D_cache.getNumSets(), self.L1D_cache.getAssociativity())
        self.l1d_cache_tab = CacheWidget(l1d_info, self.main_widget)
        self.tab_widget.addTab(self.l1d_cache_tab, "L1D Cache")

        l1i_info = CacheLevelInfo(CacheLevelType.L1I, self.L1I_cache.getNumSets(), self.L1I_cache.getAssociativity())
        self.l1i_cache_tab = CacheWidget(l1i_info, self.main_widget)
        self.tab_widget.addTab(self.l1i_cache_tab, "L1I Cache")
       
        
        l2_info = CacheLevelInfo(CacheLevelType.L2, self.L2_cache.getNumSets(), self.L2_cache.getAssociativity())
        self.l2_cache_tab = CacheWidget(l2_info, self.main_widget)
        self.tab_widget.addTab(self.l2_cache_tab, "L2 Cache")

        l3_info = CacheLevelInfo(CacheLevelType.L3, self.L3_cache.getNumSets(), self.L3_cache.getAssociativity())
        self.l3_cache_tab = CacheWidget(l3_info, self.main_widget)
        self.tab_widget.addTab(self.l3_cache_tab, "L3 Cache")

        self.updateCacheView()
        
        self.layout.addWidget(self.tab_widget, 1)  


    def updateCacheView(self):
        print("Updating cache view...")
        self.l1d_cache_tab.updateCacheData(self.L1D_cache.getStorage().getSets())
        self.l1i_cache_tab.updateCacheData(self.L1I_cache.getStorage().getSets())
        self.l2_cache_tab.updateCacheData(self.L2_cache.getStorage().getSets())
        self.l3_cache_tab.updateCacheData(self.L3_cache.getStorage().getSets())  
       

    def closeEvent(self, event):
        self.parent.cache_view_opened = False
        event.accept()

    def showEvent(self, event):
        super().showEvent(event)
        self.updateCacheView()

                
      