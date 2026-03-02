#include <csignal>
#include <iostream>

#include "device_client.h"

static DeviceClient* g_client = nullptr;

void signalHandler(int) {
    std::cout << "\nStopping client...\n";
    if (g_client) g_client->stop();
}

int main() {
    std::cout.setf(std::ios::unitbuf);
    std::cerr.setf(std::ios::unitbuf);

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    DeviceClient client;
    g_client = &client;

    std::cout << "=== StartColibriClient ===\n";
    client.run();

    return 0;
}
