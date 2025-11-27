#include <iostream>
#include <string>
#include <asio.hpp>

#pragma pack(push, 1)
struct MyPacket {
    int id;
    float value;
};
#pragma pack(pop)

int main(){

try {
    asio::io_context io;

    asio::ip::udp::socket socket(io);
    socket.open(asio::ip::udp::v4());

    

    asio::ip::udp::endpoint server_endpoint(asio::ip::make_address("127.0.0.1"), 9000);

    socket.connect(server_endpoint);

    MyPacket packet1;
    packet1.id = 1;
    packet1.value = 5;

    socket.send_to(asio::buffer(&packet1, sizeof(packet1)), server_endpoint);
    
    asio::ip::udp::endpoint sender_endpoint;

    socket.receive_from(asio::buffer(&packet1, sizeof(packet1)), sender_endpoint);

    std::cout << "Server id : " << packet1.id << ", value : " <<packet1.value << std::endl;


    return 0;

   
   
}

catch(const std::exception& e) {
     std::cerr << "Hata: " << e.what() << std::endl;
}

}