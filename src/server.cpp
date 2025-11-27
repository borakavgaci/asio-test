#include<iostream>
#include<array>
#include<asio.hpp>


#pragma pack(push, 1)
struct MyPacket {
    int id;
    float value;
};
#pragma pack(pop)


int main() {

   try{
    asio::io_context io;

    asio::ip::udp::socket socket(io, asio::ip::udp::endpoint(asio::ip::udp::v4(), 9000));

    MyPacket packet1{};
    asio::ip::udp::endpoint client;

    socket.receive_from(asio::buffer(&packet1, sizeof(packet1)), client);

  
    std::cout << "Server id : " << packet1.id << ", value : " <<packet1.value << std::endl;

    packet1.id += 1;
    packet1.value += 5;

    socket.send_to(asio::buffer(&packet1, sizeof(packet1)), client);

    

   }

   catch (const std::exception& e){
    std::cerr <<"Hata: " << e.what() << std::endl;
   }
   
    


    return 0;
}