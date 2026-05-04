#include <chrono>
#include <iostream>
#include <random>
#include <thread>

void monteCarloPi(int numberOfTrials) {
    std::random_device rd {};
    std::default_random_engine engine {rd()};
    std::uniform_real_distribution<double> darts{0.0, 1.0};
    double X {0};

    for (int i {0}; i < numberOfTrials; i++){
        // Here is how to "throw" one dart:
        double dartX {darts(engine)};
        double dartY {darts(engine)};
        
        // The distance formula tells us how far the dart is from the origin.
        double distance {std::sqrt(dartX * dartX + dartY * dartY)};
        if (distance <= 1.0) {
            // it's a hit!
            X++;
        }
    }

    // Edit this function so it becomes a LOOP of "numberOfTrials" (this is "N") iterations.
    // Count how many iterations are a HIT (this is "X").
    // After the loop, solve X = N * PI / 4 for PI.
    // Print your estimate of PI.
    // PI = 4X/N
    std::cout.setf(std::ios::showpoint);
    std::cout.setf(std::ios::fixed);
	std::cout.precision(10);

    std::cout << "PI estimate with " << numberOfTrials << "trials: " << 4 * X / numberOfTrials << std::endl;  

    // IMPORTANT: DO NOT MOVE the first 3 lines of this function into your loop.
    // You do not want to create a random_device, default_random_engine, or
    // uniform_real_distibution *in each loop*; you want to make them once,
    // and use them in the loop.

}
void monteCarloPiParallel(int numberOfTrials, int& hitCounter) {
    std::random_device rd {};
    std::default_random_engine engine {rd()};
    std::uniform_real_distribution<double> darts{0.0, 1.0};

    for (int i {0}; i < numberOfTrials; i++){
        // Here is how to "throw" one dart:
        double dartX {darts(engine)};
        double dartY {darts(engine)};
        
        // The distance formula tells us how far the dart is from the origin.
        double distance {std::sqrt(dartX * dartX + dartY * dartY)};
        if (distance <= 1.0) {
            // it's a hit!
            hitCounter++;
        }
    }

}

int main()
{
    auto start{ std::chrono::high_resolution_clock::now()};

    int numberOfTrials {20000000};
    int threadCount {4};
    int* hit_counts {new int [threadCount]};
    for (int i {0}; i < threadCount; i++){
        hit_counts[i] = 0;
    }

    //monteCarloPi(20000000);
    std::thread T1{monteCarloPiParallel, numberOfTrials / threadCount, std::ref(hit_counts[0])};
    std::thread T2{monteCarloPiParallel, numberOfTrials / threadCount, std::ref(hit_counts[1])};
    std::thread T3{monteCarloPiParallel, numberOfTrials / threadCount, std::ref(hit_counts[2])};
    std::thread T4{monteCarloPiParallel, numberOfTrials / threadCount, std::ref(hit_counts[3])};

    T1.join();
    T2.join();
    T3.join();
    T4.join();

    // calculate Pi
    int totalHits {0};
    for (int i {0}; i < threadCount; i++)
        totalHits += hit_counts[i];

    std::cout.setf(std::ios::showpoint);
    std::cout.setf(std::ios::fixed);
	std::cout.precision(10);

    std::cout << "PI estimate with " << numberOfTrials << "trials: " << 4 * (double)totalHits / numberOfTrials << std::endl;  

    auto end {std::chrono::high_resolution_clock::now()};

    // Print how long the simulation took.
    auto duration {end - start};
    std::cout << "Simulation took "
              << std::chrono::duration_cast<std::chrono::milliseconds>(duration).count()
              << " milliseconds" << std::endl;
    delete [] hit_counts;
    return 0;
}
