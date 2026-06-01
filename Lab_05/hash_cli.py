import ctypes
import os
import sys
import tkinter as tk
from tkinter import filedialog, messagebox, ttk

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
DLL_PATH = os.path.join(BASE_DIR, "hashsdllgcc.dll")

os.environ["PATH"] = BASE_DIR + os.pathsep + "C:\\msys64\\mingw64\\bin" + os.pathsep + os.environ["PATH"]

if hasattr(os, "add_dll_directory"):
    os.add_dll_directory(BASE_DIR)
    os.add_dll_directory("C:\\msys64\\mingw64\\bin")

try:
    ctypes.CDLL("libcrypto-3-x64.dll")
except Exception:
    try:
        ctypes.CDLL("C:\\msys64\\mingw64\\bin\\libcrypto-3-x64.dll")
    except Exception as e:
        print(f"[-] Dependency error: {e}")
        sys.exit(1)

try:
    dll = ctypes.CDLL(DLL_PATH)
except Exception as e:
    print(f"[-] Cannot load DLL: {e}")
    sys.exit(1)

dll.get_digest_length.argtypes = [ctypes.c_char_p]
dll.get_digest_length.restype = ctypes.c_int
dll.hash_text.argtypes = [ctypes.c_char_p, ctypes.c_char_p, ctypes.c_size_t, ctypes.POINTER(ctypes.c_ubyte), ctypes.POINTER(ctypes.c_uint)]
dll.hash_text.restype = ctypes.c_int

class HashApp:
    def __init__(self, root):
        self.root = root
        self.root.title("UIT - Cryptographic Hash Tool (Lab 5)")
        self.root.geometry("650x450")
        self.root.resizable(False, False)
        
        ttk.Label(root, text="Cryptographic Hash Tool", font=("Arial", 16, "bold")).pack(pady=10)
        
        frame_algo = ttk.LabelFrame(root, text=" 1. Select Algorithm ")
        frame_algo.pack(fill="x", padx=15, pady=5)
        self.algo_var = tk.StringVar(value="sha256")
        algos = ["sha256", "sha3-256", "md5", "sha512", "sha3-512", "sm3"]
        self.algo_combo = ttk.Combobox(frame_algo, textvariable=self.algo_var, values=algos, state="readonly")
        self.algo_combo.pack(padx=10, pady=10, fill="x")
        
        self.tab_control = ttk.Notebook(root)
        self.tab_text = ttk.Frame(self.tab_control)
        self.tab_file = ttk.Frame(self.tab_control)
        self.tab_control.add(self.tab_text, text=" Hash String ")
        self.tab_control.add(self.tab_file, text=" Hash File ")
        self.tab_control.pack(expand=1, fill="both", padx=15, pady=5)
        
        ttk.Label(self.tab_text, text="Enter text input:").pack(anchor="w", padx=10, pady=5)
        self.text_input = tk.Text(self.tab_text, height=4)
        self.text_input.pack(fill="x", padx=10, pady=5)
        self.text_input.insert("1.0", "NguyenMinhHoang@24520557_01012005")
        
        frame_file_select = ttk.Frame(self.tab_file)
        frame_file_select.pack(fill="x", padx=10, pady=20)
        self.file_path_var = tk.StringVar()
        self.file_entry = ttk.Entry(frame_file_select, textvariable=self.file_path_var, state="readonly")
        self.file_entry.pack(side="left", expand=True, fill="x", padx=(0, 5))
        ttk.Button(frame_file_select, text="Browse...", command=self.browse_file).pack(side="right")
        
        ttk.Button(root, text="GENERATE HASH DIGEST", command=self.process_hash).pack(pady=15)
        
        frame_output = ttk.LabelFrame(root, text=" Output Result (Hex) ")
        frame_output.pack(fill="x", padx=15, pady=5)
        self.output_entry = ttk.Entry(frame_output, font=("Consolas", 10))
        self.output_entry.pack(padx=10, pady=10, fill="x")

    def browse_file(self):
        file_selected = filedialog.askopenfilename()
        if file_selected:
            self.file_path_var.set(file_selected)

    def process_hash(self):
        algo = self.algo_var.get().encode("utf-8")
        current_tab = self.tab_control.index(self.tab_control.select())
        
        if current_tab == 0:
            data = self.text_input.get("1.0", "end-1c").encode("utf-8")
        else:
            path = self.file_path_var.get()
            if not path or not os.path.exists(path):
                messagebox.showwarning("Warning", "Please select a valid file first!")
                return
            with open(path, "rb") as f:
                data = f.read()
                
        digest_size = dll.get_digest_length(algo)
        if digest_size == -1:
            messagebox.showerror("Error", "Unsupported algorithm!")
            return
            
        out_buffer = (ctypes.c_ubyte * digest_size)()
        out_len = ctypes.c_uint(digest_size)
        
        result = dll.hash_text(algo, data, len(data), out_buffer, ctypes.byref(out_len))
        if result == 1:
            hex_digest = "".join(f"{out_buffer[i]:02x}" for i in range(out_len.value))
            self.output_entry.delete(0, tk.END)
            self.output_entry.insert(0, hex_digest)
        else:
            messagebox.showerror("Error", "Hashing failed inside DLL.")

def run_cli():
    algorithm_name = sys.argv[1].lower().encode("utf-8")
    mode = sys.argv[2]
    payload = sys.argv[3]
    
    file_content = b""
    if mode == "-s":
        file_content = payload.encode("utf-8")
        print(f"Input (text): {payload}")
    elif mode == "-f":
        file_path = os.path.join(BASE_DIR, payload)
        if not os.path.exists(file_path):
            print(f"[-] Missing file: {file_path}")
            sys.exit(1)
        with open(file_path, "rb") as f:
            file_content = f.read()
        print(f"Input (file): {payload}")
    else:
        print("[-] Invalid mode. Use -s or -f")
        sys.exit(1)
        
    digest_size = dll.get_digest_length(algorithm_name)
    if digest_size == -1:
        print(f"[-] Unsupported algorithm: {sys.argv[1]}")
        sys.exit(1)
        
    out_buffer = (ctypes.c_ubyte * digest_size)()
    out_len = ctypes.c_uint(digest_size)
    
    result = dll.hash_text(algorithm_name, file_content, len(file_content), out_buffer, ctypes.byref(out_len))
    if result == 1:
        hex_digest = "".join(f"{out_buffer[i]:02x}" for i in range(out_len.value))
        print(f"Algorithm:    {sys.argv[1]}")
        print(f"Hash Digest:  {hex_digest}")
    else:
        print("[-] Hashing failed inside DLL.")

if __name__ == "__main__":
    if len(sys.argv) == 2 and sys.argv[1] == "--gui":
        window = tk.Tk()
        app = HashApp(window)
        window.mainloop()
    elif len(sys.argv) >= 4:
        run_cli()
    else:
        print("Usage CLI: python hash_cli.py [algo] [-s text / -f path]")
        print("Usage GUI: python hash_cli.py --gui")