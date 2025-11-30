#include <iostream>
#include <vector>
#include <random>
#include <cmath> // For std::cos and std::sin
#include <chrono>
#include <thread>
#include "rbf_unit.h"

// --- Function to generate sample data in a square ---
std::vector<std::vector<double>> generate_sample_data(int num_points) {
    std::vector<std::vector<double>> data;
    std::mt19937 rng(1234); // Fixed seed for reproducibility
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (int i = 0; i < num_points; ++i) {
        data.push_back({dist(rng), dist(rng)});
    }
    return data;
}

// --- Function to generate sample data in a circle/annulus ---
std::vector<std::vector<double>> generate_circle_sample_data(int num_points) {
    std::vector<std::vector<double>> data;
    std::mt19937 rng(1234); // Fixed seed
    std::uniform_real_distribution<double> angle_dist(0.0, 2.0 * M_PI);
    std::normal_distribution<double> radius_dist(0.35, 0.05); // Mean radius 0.35, with some noise

    for (int i = 0; i < num_points; ++i) {
        double angle = angle_dist(rng);
        double radius = radius_dist(rng);

        // Convert polar to cartesian and center it in the 0.0-1.0 range
        double x = 0.5 + radius * std::cos(angle);
        double y = 0.5 + radius * std::sin(angle);

        data.push_back({x, y});
    }
    return data;
}


int main() {
    std::cout << "Starting GNG training for live visualization..." << std::endl;

    GrowingNeuralGas gng;
    auto sample_data = generate_circle_sample_data(80000); // More points for a longer run
    const std::string output_filename = "network.json";
    const int export_interval = 200; // Export every 200 steps

    // Train the network
    for (int i = 0; i < sample_data.size(); ++i) {
        gng.train(sample_data[i]);
        std::this_thread::sleep_for(std::chrono::microseconds(100));

        // Periodically export the network state for live viewing
        if (i % export_interval == 0) {
            gng.export_to_json(output_filename);
            std::cout << "Step " << i << ": Exported state with " << gng.getNodeCount() << " nodes." << std::endl;
        }
    }

    // Final export
    gng.export_to_json(output_filename);
    std::cout << "Training complete. Final state exported." << std::endl;

    return 0;
}
