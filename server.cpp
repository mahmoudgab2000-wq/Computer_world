// COMPUTER WORLD - tiny Windows C++ web server for the static project.
// Build with MinGW: g++ server.cpp -o ComputerWorld.exe -lws2_32
// Build with MSVC: cl server.cpp ws2_32.lib
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <filesystem>
#pragma comment(lib, "Ws2_32.lib")
namespace fs = std::filesystem;
std::string mime(const std::string& p){
 auto ext=fs::path(p).extension().string();
 if(ext==".html") return "text/html; charset=utf-8";
 if(ext==".css") return "text/css; charset=utf-8";
 if(ext==".js") return "application/javascript; charset=utf-8";
 if(ext==".png") return "image/png";
 if(ext==".jpg"||ext==".jpeg") return "image/jpeg";
 if(ext==".svg") return "image/svg+xml";
 return "application/octet-stream";
}
int main(){
 WSADATA wsa{}; if(WSAStartup(MAKEWORD(2,2),&wsa)!=0){std::cerr<<"Winsock initialization failed\n";return 1;}
 SOCKET server=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP); if(server==INVALID_SOCKET){std::cerr<<"Socket error\n";WSACleanup();return 1;}
 sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_addr.s_addr=htonl(INADDR_ANY);addr.sin_port=htons(8080);
 if(bind(server,(sockaddr*)&addr,sizeof(addr))==SOCKET_ERROR||listen(server,SOMAXCONN)==SOCKET_ERROR){std::cerr<<"Could not start server on port 8080.\n";closesocket(server);WSACleanup();return 1;}
 std::cout<<"Computer World is running at http://localhost:8080\nPress Ctrl+C to stop.\n";
 while(true){SOCKET client=accept(server,nullptr,nullptr);if(client==INVALID_SOCKET)continue;
 char buffer[4096]{};int received=recv(client,buffer,sizeof(buffer)-1,0);if(received<=0){closesocket(client);continue;}
 std::istringstream req(std::string(buffer,received));std::string method,path,version;req>>method>>path>>version;
 if(method!="GET"){std::string body="Method Not Allowed";std::string h="HTTP/1.1 405 Method Not Allowed\r\nContent-Length: "+std::to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body;send(client,h.c_str(),(int)h.size(),0);closesocket(client);continue;}
 if(path=="/")path="/index.html";
 // Restrict file access to this project folder; reject traversal.
 if(path.find("..")!=std::string::npos){path="/404.html";}
 std::string file=path.substr(1);std::ifstream in(file,std::ios::binary);std::string body;
 if(in){std::ostringstream contents;contents<<in.rdbuf();body=contents.str();}else body="<h1>404 - File not found</h1>";
 int status=in?200:404;std::string reason=in?"OK":"Not Found";
 std::string header="HTTP/1.1 "+std::to_string(status)+" "+reason+"\r\nContent-Type: "+mime(file)+"\r\nContent-Length: "+std::to_string(body.size())+"\r\nConnection: close\r\nCache-Control: no-cache\r\n\r\n";
 send(client,header.c_str(),(int)header.size(),0);size_t sent=0;while(sent<body.size()){int n=send(client,body.data()+sent,(int)(body.size()-sent),0);if(n<=0)break;sent+=(size_t)n;}closesocket(client);
 }
 closesocket(server);WSACleanup();return 0;
}
