#include <iostream>
#include <thread>
#include <chrono>
#include <mqtt/async_client.h>
#include "file_read.h"

int main() {
    try {
        FileReader conf("conf.ini");

        std::string server = "tcp://" + conf.get("sender", "server") + ":" + conf.get("sender", "port");
        std::string user   = conf.get("sender", "username");
        std::string pass   = conf.get("sender", "password");
        std::string topic  = conf.get("topic", "name");

        mqtt::async_client client(server, "sender_client");
        mqtt::connect_options connOpts;
        connOpts.set_user_name(user);
        connOpts.set_password(pass);

        std::cout << "Connecting sender to " << server << "..." << std::endl;
        client.connect(connOpts)->wait();

        for (int i = 1; i <= 5; i++) {
            std::string msg = "Hello MQTT " + std::to_string(i);
            client.publish(topic, msg.c_str(), msg.size(), 1, false)->wait();
            std::cout << "Sent: " << msg << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        client.disconnect()->wait();
        std::cout << "Sender disconnected." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Sender error: " << e.what() << std::endl;
    }
}
