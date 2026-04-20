# GC (Garbage Collector)

A C-based garbage collector implementation featuring two algorithms: Reference Counting and Mark & Sweep.

## Supported Object Types

- INTEGER
- FLOAT
- STRING
- VECTOR
- ARRAY

## Garbage Collection Algorithms

### 1. Reference Counting

Reference counting is a simple, incremental GC algorithm that tracks the number of references pointing to each object.

**How it works:**
- Each object has a `ref_count` field
- When an object is created, its reference count is initialized to 1
- `inc_ref_count()` increments the reference count when a new reference is created
- `dec_ref_count()` decrements the reference count; when it reaches 0, the object is freed

**Implementation location:** `Objects/python-objects.c:85-97`

**Advantages:**
- Simple to implement
- Incremental - objects are freed immediately when no longer referenced
- Predictable memory usage

**Limitations:**
- Cannot handle circular references (e.g., object A references B, and B references A)
- Overhead of maintaining reference counts for all objects

### 2. Mark and Sweep

Mark and Sweep is a tracing GC algorithm that identifies and reclaims unreachable objects.

**How it works:**
- **Mark Phase:** Starting from root references (frames), recursively mark all reachable objects as "alive"
- **Trace Phase:** Traverse the object graph to find all reachable objects
- **Sweep Phase:** Release all unmarked (unreachable) objects

**Implementation location:** `VM/vm.c:7-90`

**Functions:**
- `mark(VM* vm)` - Marks root objects from frames (`VM/vm.c:92-105`)
- `trace(VM* vm)` - Traces and blackens reachable objects (`VM/vm.c:31-50`)
- `sweep(VM* vm)` - Frees unreachable objects (`VM/vm.c:13-29`)
- `do_garpage_collection(VM* vm)` - Executes full mark-and-sweep cycle (`VM/vm.c:7-11`)

**Advantages:**
- Can handle circular references
- No reference count overhead

**Limitations:**
- Requires stopping the program to perform collection (non-incremental)
- More complex implementation

## Building and Running

```bash
gcc -o main main.c VM/vm.c Objects/python-objects.c Stack/stack.c -lm
./main
```