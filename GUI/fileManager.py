


class FileManager:
    def __init__(self):
        pass
        self.file_name = None
        self.file_path = None

    def load_program(self, program_path, type="bin"):
        self.file_path = program_path
        self.file_name = program_path.split("/")[-1].split(".")[0] # Extract the file name from the path
        print(f"program_name: {self.file_name}")
        with open(program_path, "r") as file:
            program_data = file.read()
            if type == "txt":
                program_bytes = bytes.fromhex(program_data)
                return program_bytes
            elif type == "bin":
                program_bytes = file.read()
                return program_bytes
            print(f"Program loaded from {program_path} as {type}.")
            print(f"Program bytes: {list(program_bytes)}")