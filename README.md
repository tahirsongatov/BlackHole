This project is my own implementation of the shader calculation on the CPU, which was written in C (I lost the original source), the SFML library render was used, and I also parallelized the calculation by making a small static thread pool that does not accept tasks but performs only one task on multiple threads.

Results:
1 thread   - time between frames 464ms
16 threads - time between frames 36ms