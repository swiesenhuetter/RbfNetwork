#include <iostream>
#include <vector>
#include <random>
#include <cmath> // For std::cos and std::sin
#include "rbf_unit.h"

// Function to generate some sample data
std::vector<std::vector<double>> generate_square_sample_data(int num_points) {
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
    std::cout << "Starting GNG training..." << std::endl;

    GrowingNeuralGas gng;
    // Generate data in a circle shape
    auto sample_data = generate_circle_sample_data(5000);

    // Train the network
    for (const auto& data_point : sample_data) {
        gng.train(data_point);
    }

    std::cout << "Training complete. Network has " << gng.getNodeCount() << " nodes." << std::endl;

    // Export the final network state
    const std::string output_filename = "network.json";
    gng.export_to_json(output_filename);

    std::cout << "Network state exported to " << output_filename << std::endl;

    return 0;
}
