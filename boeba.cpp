#include <iostream>
#include <fstream>
#include <random>

using namespace std;

int main(int argc, char** argv) {
    const uint16_t duration = 10;
    const uint8_t bpm = 120;

    // Init variables
    const uint16_t sample_rate = 44100;
    uint32_t num_samples = duration * sample_rate; // Number of samples (assuming 1 second at 48kHz)
    int16_t samples[num_samples] = {0};
    srand(time(NULL));

    // Loop
    for (size_t i = 0; i < num_samples; ++i) {
        samples[i] = 32767;
    }

    // Write buffer to a raw file
    ofstream raw_file("output.raw", ios::out | ios::binary);
    if (!raw_file.is_open()) {
        cerr << "Error: Unable to open file for writing!" << endl;
        return 1;
    }
    for (size_t i = 0; i < num_samples; ++i) {
        raw_file.write(reinterpret_cast<const char*>(&samples[i]), sizeof(int16_t));
    }
    raw_file.close();
    cout << "Waveform written to 'output.raw'" << endl;

    // Plot buffer
    ofstream dataFile("output.txt", std::ofstream::out | std::ofstream::trunc);
    for (uint32_t i = 0; i < num_samples; ++i) {
        dataFile << static_cast<float>(i)/sample_rate << " " << samples[i]/32767.0f << "\n";
    }
    cout << "Data written to output.txt" << endl;
    dataFile.close();

    return 0;
}
