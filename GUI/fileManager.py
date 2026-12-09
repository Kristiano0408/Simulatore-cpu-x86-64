import csv
import pandas as pd
from stats import CacheStats
from simulator import CacheLevelStats
from dataclasses import asdict

class FileManager:
    def __init__(self):
        self.file_name = None
        self.file_path = None
        self.json_path = None
        self.stats_inside: list = None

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
            
    def saveStatsToCSV(self, cache_stats: CacheStats):
        if self.file_path is None:
            print("No program loaded. Cannot save stats.")
            return
        
        self.csv_path = self.file_name + "_cache_stats.csv"
        print(f"Saving cache stats to {self.csv_path}...")
        df = pd.DataFrame([self.convertToDict(cache_stats)])
        df.to_csv(self.csv_path,mode="a", header=True, index=False)
        


        
            
    def convertToDict(self, cache_stats: CacheStats):
        
        dict = {"Configuration": ";".join([cache_stats.l1d_info.__str__(), cache_stats.l1i_info.__str__(), cache_stats.l2_info.__str__(), cache_stats.l3_info.__str__()])}
        
        L1Dstats = cache_stats.global_stats.L1D
        L1Istats = cache_stats.global_stats.L1I
        L2stats = cache_stats.global_stats.L2
        L3stats = cache_stats.global_stats.L3
        
        levels = {
            "L1D": L1Dstats,
            "L1I": L1Istats,
            "L2": L2stats,
            "L3": L3stats
        }
        
        for level_name, level_stats in levels.items():
            stats_dict = self.convertCacheLevelStatsToDict(level_stats)
            for key, value in stats_dict.items():
                dict[f"{level_name}_{key}"] = value
        
        dict["global_totalAccesses"] = cache_stats.global_stats.totalAccesses
        dict["global_totalHits"] = cache_stats.global_stats.totalHits
        dict["global_totalMisses"] = cache_stats.global_stats.totalMisses
        dict["ramAccessesRead"] = cache_stats.global_stats.ramAccessesRead
        dict["ramAccessesWrite"] = cache_stats.global_stats.ramAccessesWrite
        
        return dict

        
    
    
    def convertCacheLevelStatsToDict(self, stats: CacheLevelStats):
        return {
            "readHits": stats.readHits,
            "readMisses": stats.readMisses,
            "writeHits": stats.writeHits,
            "writeMisses": stats.writeMisses,
            "cleanEvictions": stats.cleanEvictions,
            "dirtyEvictions": stats.dirtyEvictions,
            "totalAccesses": stats.totalAccesses,
            "totalEvictions": stats.totalEvictions,
            "totalHits": stats.totalHits,
            "totalMisses": stats.totalMisses,
            "totalReads": stats.totalReads,
            "totalWrites": stats.totalWrites
        }
        
   

        