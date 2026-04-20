#include <iostream>
#include <vector>
#include <omp.h>  //Include OpenMp header for thread functions
#include <chrono> //Include for high-precision timing

using namespace std;

int main(int argc, char* argv[]){
//Check if user provided the required 2 arguments(n and threads)
if(argc <3) {
	cerr << "Usage:" << argv[0] << " <n> <threads> " << endl;
	return 1;
}

// Convert command line arguments from strings to integers
int n = atoi(argv[1]);
int num_threads = atoi(argv[2]);

// Initialize vectors A,B, and C with size n
vector<int> A(n);
vector<int> B(n);
vector<int> C(n);

//Populate A and B according to assignment rules
//A: 1,2,3... | B: n, n-1, n-2...

for (int i = 0; i < n; i++) {
A[i] = i + 1;
B[i] = n - i;
}

// Capture the starting time before parallel execution
auto start_time = chrono::high_resolution_clock::now();

// Start of the OpenMP parallel region
#pragma omp parallel num_threads(num_threads)
{

// Get the unique ID of the current thread (0,1,2...)
int myid = omp_get_thread_num();

// Get the total number of threads actually created
int p = omp_get_num_threads();

// Calculate the base number of elements each thread handles
int chunk_size = n / p;

// Determine the starting index for this specific thread
int mystart = myid * chunk_size;
int myend;

// Condition to handle the remainder:
// If this is the last thread, set its end to the very end of the vector (n)
if(myid == p - 1) {
myend = n;
} else{
// Otherwise, set end to the next threads start
myend = mystart + chunk_size;
}

// Every thread exercutes its specific range of the vector
for (int i = mystart; i < myend; i++) {
C[i] = A[i] + B[i];
}

// Debug print for small vector sizes to show distribution
if (n <= 100) {
printf("Thread %d processing indices %d to %d\n", myid, mystart, myend - 1);
}
}

// Capture the end time after all threads finish
auto end_time = chrono::high_resolution_clock::now();
chrono::duration<double> elapsed = end_time - start_time;

// Validation loop: Each C[i] should be (n + 1)
bool success = true;
for(int i = 0; i < n; i++) {
	if (C[i] != ( n + 1)) {
cout<< "Index " << i << " failed: Expected " << (n+1) << " but got "<< C[i]<<endl;
	success = false;
	break;
}
}

// Output results

cout<< "-------------------------------" << endl;
cout<< "Threads used: " << num_threads << endl;
cout<< "Time: " << elapsed.count() << "seconds" << endl;
cout<< "Results: " <<(success ? "SUCCESS (All elements are correct) " : 
"Failure ") << endl;
cout<< "------------------------------" << endl;

return 0;
}
