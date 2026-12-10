
import simulator
from docks import CacheDock, RegisterDock, MemoryDock, PipelineDock
from menuBar import MenuBar
from fileManager import FileManager
from logsWindow import LogsWindow
from cacheView import CacheView
from signals import Signals
from stats import CacheStats, CacheLevelStatsData
from PySide6.QtWidgets import QApplication,QMainWindow,QWidget, QFileDialog, QMessageBox
from PySide6.QtGui import QShortcut, QKeySequence, QAction
import PySide6.QtCore as QtCore
import sys


DockArea = QtCore.Qt.DockWidgetArea






class SimulatorGUI(QMainWindow):

       
    
    def __init__(self):
        super().__init__()
        self.resize(1200, 800)

        self.signals = Signals()
        self.signals.cache_updated.connect(self.onCacheUpdated)  # Connect the cache_updated signal to the onCacheUpdated method

        self.bus = simulator.Bus()
        self.cpu = self.bus.getCPU()
        self.memory = self.bus.getMemory()
        self.registers = self.cpu.getRegisters()
        self.pipeline = self.cpu.getPipeline()
        self.cache = self.cpu.getCacheManager()
        self.cycle = 0
        self.finished = False
        
        self.file_manager = FileManager(self)
        self.logs_window = LogsWindow(self)
        self.log_window_opened = False
        self.cache_view = CacheView(self)
        self.cache_view_opened = False

        self.setMenuBar(MenuBar(self))
        self.menuBar().open_file_action.triggered.connect(self.open_program)
        self.menuBar().save_stats_to_json_action.triggered.connect(self.saveStatsToCSV)
        self.menuBar().run_steps_action.triggered.connect(self.run_steps)
        self.menuBar().run_all_action.triggered.connect(self.run_all)
        self.menuBar().showlogs_action.triggered.connect(self.show_logs_window)
        self.menuBar().showcache_action.triggered.connect(self.show_cache_view)



       

        self.setCentralWidget(QWidget())
        self.register_dock = RegisterDock(self)
        self.cache_dock = CacheDock(self)
        self.pipeline_dock = PipelineDock(self)
        self.memory_dock = MemoryDock(self)
        self.addDockWidget(DockArea.TopDockWidgetArea, self.register_dock)
        self.addDockWidget(DockArea.LeftDockWidgetArea, self.memory_dock)
        self.addDockWidget(DockArea.RightDockWidgetArea, self.cache_dock)
        self.addDockWidget(DockArea.BottomDockWidgetArea, self.pipeline_dock)

        
        

        """self.memory.setDataPartial([
            0x2C, 0x03,
            0x2D, 0x05,0x00,0x00,0x00,
            0x80, 0xEB, 0x01,
            0x81, 0xE9, 0xFF,0xFF,0xFF,0xFF,
            0x83, 0xEA, 0x02
        ], 0)"""
        """self.memory.setDataPartial([
            0xB1, 0x22,
            0x48, 0x89, 0x06,       # MOV [RSI], RAX
            0x41, 0xB8, 0x78, 0x56, 0x34, 0x12, 0x00, 0x00, 0x00, 0x00,
        ], 0)"""

    def saveStatsToCSV(self):
        if not self.program_loaded():
            return
        if not self.finished:
            print_dialog = QMessageBox(self)
            print_dialog.warning(self, "Program Not Finished", "Program Not finished. Please run the program to completion before saving stats.")
            return
        L1Dcache = self.cache.getL1DCache()
        L1Icache = self.cache.getL1ICache()
        L2cache = self.cache.getL2Cache()
        L3cache = self.cache.getL3Cache()
        cache_stats = CacheStats(
            global_stats=simulator.Stats.getInstance().getGlobalCacheStats(),
            l1d_info=self.buildCacheLevelStatsData(L1Dcache),
            l1i_info= self.buildCacheLevelStatsData(L1Icache),
            l2_info= self.buildCacheLevelStatsData(L2cache),
            l3_info= self.buildCacheLevelStatsData(L3cache)
        )
        self.file_manager.saveStatsToCSV(cache_stats)
        
    def buildCacheLevelStatsData(self,cache_level):
        return CacheLevelStatsData(
            level_type=cache_level.getCacheLevelType(),
            n_sets=cache_level.getNumSets(),
            associativity=cache_level.getAssociativity(),
            replacement_policy=cache_level.getReplacementPolicyType(),
            write_policy=cache_level.getWritePolicyType()
        )

    def drain_logs(self):
        event_log = simulator.EventLog.getInstance()
        self.logs_window.load_logs(event_log)
        

    def program_loaded(self): #possibile uso di file_manager.file_name per verificare se un programma è stato caricato
        if self.file_manager.file_name is None:
            print_dialog = QMessageBox(self)
            print_dialog.warning(self, "Program Not Loaded", "Program Not loaded. Please load a program before executing steps.")
            return False
        return True


    def on_space_press(self):

        if self.finished:
            print("Program already finished. No further steps can be executed.")
            return
        if(self.cycle >= 100):
            print("Program finished")
            self.cache.flushAllCaches()  # Flush all caches when the program finishes
            self.cache_dock.update_cache_view()  # Update the cache view after flushing
            self.memory_dock.update_memory_view()  # Update the memory view after flushing
            self.finished = True
            return
        self.cycle += 1
        print("STEP CPU")
        self.cpu.cpuStep()
        self.drain_logs()
        self.cache_dock.update_cache_view()
        self.register_dock.update_register_labels()
        self.pipeline_dock.update_pipeline_view()
        self.memory_dock.update_memory_view()  # Aggiorna la vista della memoria dopo lo step della CPU

#########################################################################################################################################

    def show_logs_window(self):
        self.logs_window.show()
        self.log_window_opened = True

    def show_cache_view(self):
        self.cache_view.show()
        self.cache_view_opened = True
    

###########################################################################################################################################

    def open_program(self):
        file_dialog = QFileDialog(self)
        file_dialog.setNameFilter("Program Files (*.bin, *.txt)")
        if file_dialog.exec():
            selected_files = file_dialog.selectedFiles()
            if selected_files:
                program_path = selected_files[0]
                print(f"Selected program file: {program_path}")
                type = "bin" if program_path.endswith(".bin") else "txt"
                program_bytes = self.file_manager.load_program(program_path, type)
                if program_bytes is not None:
                    self.memory.setDataPartial(list(program_bytes), 0)  # Load program into memory
                    self.memory_dock.update_memory_view()  # Update the memory view after loading the program
    
    def onCacheUpdated(self):
        if(self.cache_view_opened):
            self.cache_view.updateCacheView()
#############################################################################################################################################

    def run_steps(self):

        if not self.program_loaded():
            return
        self.shortcut_space_run_steps = QShortcut(QKeySequence("Space"), self)
        self.shortcut_space_run_steps.activated.connect(self.on_space_press)
        return
        

    def run_all(self):

        if not self.program_loaded():
            return
        print("run")
        while self.cycle <= 100:
            self.cycle += 1
            print("STEP CPU")
            self.cpu.cpuStep()
            self.drain_logs()
            self.cache_dock.update_cache_view()
            self.register_dock.update_register_labels()
            self.pipeline_dock.update_pipeline_view()
            self.memory_dock.update_memory_view()  # Aggiorna la vista della memoria dopo lo step della CPU
        
        self.finished = True
        self.cache.flushAllCaches()  # Flush all caches when the program finishes
        self.cache_dock.update_cache_view()  # Update the cache view after flushing
        self.memory_dock.update_memory_view()  # Update the memory view after flushing
            
            
        return

#########################################################################################################################################

if __name__ == "__main__":
    app = QApplication(sys.argv)
    window = SimulatorGUI()
    window.show()
    sys.exit(app.exec())

