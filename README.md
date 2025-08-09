# C++ LeetCode-Style Local Runner

This repository is a **local framework** to test your C++ solutions in a LeetCode-like environment.  
You write your method, bind it in `registry.h`, specify the method name in `config/method.txt`, and run it locally.  
Inputs are taken from `io/input.txt` and outputs are written to `io/output.txt`.

---

## 📂 Folder Structure

```

leetcode-cpp/
├── .vscode/                # VS Code build/run tasks
│   ├── tasks.json
│   └── launch.json
├── config/
│   └── method.txt          # Name of the method to run
├── io/
│   ├── input.txt           # Test case inputs
│   └── output.txt          # Program outputs
├── src/
│   ├── main.cpp            # Runner: parses input, calls method, writes output
│   ├── solution.h          # Your solution methods go here
│   ├── framework/          # Input parsing, serialization, type definitions
│   │   ├── types.h
│   │   ├── parse.h
│   │   ├── serialize.h
│   │   ├── binders.h
│   │   └── registry.h
├── build/                  # Compiled binary output
└── README.md

````

---

## ⚙️ Setup

1. **Clone this repository**
   ```bash
   git clone https://github.com/<your-username>/<your-repo>.git
   cd <your-repo>

2. **Open in VS Code**

   * File → Open Folder → select this project.
   * Install the **C/C++ extension** for IntelliSense and build support.

3. **Install a C++17 compiler**

   * **Ubuntu/Debian**:

     ```bash
     sudo apt install g++
     ```
   * **Mac**:

     ```bash
     brew install gcc
     ```
   * **Windows**: Install **MinGW-w64** or enable **MSVC**.

---

## 🚀 How to Run

### 1️⃣ Add your solution

* Open `src/solution.h`
* Implement your function inside the `Solution` class
  (match parameter/return types exactly as in LeetCode):

```cpp
std::vector<int> twoSum(const std::vector<int>& nums, int target) {
    std::unordered_map<int,int> seen;
    for (int i = 0; i < (int)nums.size(); ++i) {
        int need = target - nums[i];
        if (seen.count(need)) return {seen[need], i};
        seen[nums[i]] = i;
    }
    return {};
}
```

---

### 2️⃣ Bind your method

* Open `src/framework/registry.h`
* In `registerAll(...)`, add a binding line:

```cpp
R["twoSum"] = make2(&Solution::twoSum);
```

> Use `make1`, `make2`, `make3` for functions with 1, 2, or 3 parameters.

---

### 3️⃣ Set the method to run

* Open `config/method.txt` and write the method name exactly as in the binding:

```
twoSum
```

---

### 4️⃣ Add test cases

* Open `io/input.txt`
* Each line is one testcase, in JSON format (just like LeetCode):

```
[[2,7,11,15],9]
[[3,2,4],6]
[[3,3],6]
```

---

### 5️⃣ Build & Run

In VS Code:

* Press `Ctrl+Shift+B` (Windows/Linux) or `Cmd+Shift+B` (Mac)
* Choose **Build & Run (from config)**
  This compiles and runs using the method in `config/method.txt`.

Output is saved in `io/output.txt`:

```
[0,1]
[1,2]
[0,1]
```

---

## 🧩 Supported Types

The framework parser/serializer supports:

* `int`, `double`, `bool`, `string`
* `vector<T>` (e.g. `[1,2,3]`)
* Nested vectors (e.g. `[[1,2],[3,4]]`)
* Linked lists (e.g. `[1,2,3]`)
* Binary trees (e.g. `[3,9,20,null,null,15,7]`)

---

## 📌 Example: Running a Tree Problem

**solution.h**

```cpp
int maxDepth(TreeNode* root) {
    if (!root) return 0;
    return 1 + std::max(maxDepth(root->left), maxDepth(root->right));
}
```

**registry.h**

```cpp
R["maxDepth"] = make1(&Solution::maxDepth);
```

**method.txt**

```
maxDepth
```

**input.txt**

```
[3,9,20,null,null,15,7]
[]
```

**output.txt**

```
3
0
```

---

## 🛠 Build Tasks in VS Code

We provide preconfigured tasks:

* **Build** — compile `src/main.cpp` into `build/app`
* **Run (from config)** — run using method in `config/method.txt`
* **Build & Run (from config)** — compile and run (default for `Ctrl+Shift+B`)
* **Run (prompt)** — asks for method name each time

---

