#include <iostream>
#include <mqtt/async_client.h>
#include "file_read.h"

class callback : public virtual mqtt::callback {
public:
    void message_arrived(mqtt::const_message_ptr msg) override {
        std::cout << "Received on topic " << msg->get_topic() 
                  << ": " << msg->to_string() << std::endl;
    }
};

int main() {
    try {
        FileReader conf("conf.ini");

        std::string server = "tcp://" + conf.get("reciever", "server") + ":" + conf.get("reciever", "port");
        std::string user   = conf.get("reciever", "username");
        std::string pass   = conf.get("reciever", "password");
        std::string topic  = conf.get("topic", "name");

        mqtt::async_client client(server, "receiver_client");
        mqtt::connect_options connOpts;
        connOpts.set_user_name(user);
        connOpts.set_password(pass);

        callback cb;
        client.set_callback(cb);

        std::cout << "Connecting receiver to " << server << "..." << std::endl;
        client.connect(connOpts)->wait();
        client.start_consuming();
        client.subscribe(topic, 1)->wait();

        std::cout << "Receiver subscribed to " << topic << std::endl;
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();

        client.stop_consuming();
        client.disconnect()->wait();
        std::cout << "Receiver disconnected." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Receiver error: " << e.what() << std::endl;
    }
}
