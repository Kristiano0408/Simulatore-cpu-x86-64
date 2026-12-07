
from PySide6.QtWidgets import QMainWindow, QWidget, QVBoxLayout, QTabWidget, QPlainTextEdit
from simulator import EventLog, LogEntry, CacheDataLogEntry, MemoryDataLogEntry, OperandDataLogEntry, Result, EventType, ErrorType, ComponentType, OperandType, Register


class LogsWindow(QMainWindow):

    def __init__(self, parent=None):
        super().__init__(parent)
        self.parent = parent
        self.setWindowTitle("Logs")
        self.setGeometry(100, 100, 600, 400)

        self.main_widget = QWidget(self)
        self.setCentralWidget(self.main_widget)
        self.layout = QVBoxLayout(self.main_widget)
        

        self.tab_widget = QTabWidget(self.main_widget)
        

        self.full_log_tab = QPlainTextEdit(self.main_widget)
        self.full_log_tab.setReadOnly(True)
        self.cache_log_tab = QPlainTextEdit(self.main_widget)
        self.cache_log_tab.setReadOnly(True)
        self.memory_log_tab = QPlainTextEdit(self.main_widget)
        self.memory_log_tab.setReadOnly(True)
        self.operand_log_tab = QPlainTextEdit(self.main_widget)
        self.operand_log_tab.setReadOnly(True)
        self.tab_widget.addTab(self.full_log_tab, "Full Log")
        self.tab_widget.addTab(self.cache_log_tab, "Cache Log")
        self.tab_widget.addTab(self.memory_log_tab, "Memory Log")
        self.tab_widget.addTab(self.operand_log_tab, "Operand Log")

        self.layout.addWidget(self.tab_widget,1)
        



    def load_logs(self, event_log: EventLog):
        while event_log.getCacheDataLogSize() > 0:
            entry: CacheDataLogEntry = event_log.getCacheDataLogEntry()
            result: Result = entry.logEntry.result
            error_type: ErrorType = result.errorInfo.error
            event_type: EventType = result.errorInfo.event
            if(event_type == EventType.CACHE_WRITE or event_type == EventType.CACHE_EVICT or event_type == EventType.CACHE_FILL):
                self.parent.signals.cache_updated.emit()
                print("Cache updated signal emitted from LogsWindow")
            component_type: ComponentType = result.errorInfo.source
            address1 = str(entry.addressInfo1.address) if len(entry.line1) > 0 else None
            address2 = str(entry.addressInfo2.address) if len(entry.line2) > 0 else None
            if address1 and address2:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Address1: {address1}, Address2: {address2}"
            elif address1:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Address1: {address1}"
            elif not address1 and not address2:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}"

            self.full_log_tab.appendPlainText(string_representation)
            self.cache_log_tab.appendPlainText(string_representation)
        while event_log.getMemoryDataLogSize() > 0:
            entry: MemoryDataLogEntry = event_log.getMemoryDataLogEntry()
            result: Result = entry.logEntry.result
            error_type: ErrorType = result.errorInfo.error
            event_type: EventType = result.errorInfo.event
            component_type: ComponentType = result.errorInfo.source
            address = str(entry.addressLine) if len(entry.lineData) > 0 else None
            if address:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Address: {address}"
            else:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}"
            self.full_log_tab.appendPlainText(string_representation)
            self.memory_log_tab.appendPlainText(string_representation)
        while event_log.getOperandDataLogSize() > 0:
            entry: OperandDataLogEntry = event_log.getOperandDataLogEntry()
            result: Result = entry.logEntry.result
            error_type: ErrorType = result.errorInfo.error
            event_type: EventType = result.errorInfo.event
            component_type: ComponentType = result.errorInfo.source
            operand_type = entry.operandType
            operand_register = entry.operandRegister
            value = str(hex(entry.operandValue))
            if operand_type != OperandType.NONE and operand_register != Register.DummyRegister:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Operand Type: {operand_type.name}, Operand Register: {operand_register.name}, Value: {value}"
            elif operand_type != OperandType.NONE and operand_register == Register.DummyRegister:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Operand Type: {operand_type.name}, Value: {value}"
            elif operand_type == OperandType.NONE and operand_register != Register.DummyRegister:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Operand Register: {operand_register.name}, Value: {value}"
            else:
                string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}, Value: {value}"
            self.full_log_tab.appendPlainText(string_representation)
            self.operand_log_tab.appendPlainText(string_representation)
        while event_log.getGeneralLogSize() > 0:
            entry: LogEntry = event_log.getGeneralLogEntry()
            result: Result = entry.result
            error_type: ErrorType = result.errorInfo.error
            event_type: EventType = result.errorInfo.event
            component_type: ComponentType = result.errorInfo.source
            string_representation = f"Event Type: {event_type.name}, Result: {result.success}, Error Type: {error_type.name if error_type != ErrorType.NONE else 'None'}, Component Type: {component_type.name if component_type != ComponentType.UNKNOWN else 'Unknown'}"
            self.full_log_tab.appendPlainText(string_representation)


    def closeEvent(self, event):
        self.parent.log_window_opened = False
        event.accept()