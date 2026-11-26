#include <arpa/inet.h>
#include <cerrno>
#include <cstddef>
#include <cstring>
#include <format>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

struct sockaddr_in sa{}; // IPV4
struct hostent *he;
char ip4[INET_ADDRSTRLEN];

struct in_addr ipv4addr; // IPV4
char host[NI_MAXHOST];
char service[NI_MAXSERV];

int main(int argc, char *argv[]) {
  sa.sin_family = AF_INET;
  sa.sin_port = htons(80);
  try {
    int ip = inet_pton(AF_INET, "198.13.17.85", &(sa.sin_addr));
    if (ip == 1) {
      std::cout << "[+] Ip stored in sa.in_addr: " << &(sa.sin_addr) << '\n';
      // that's the binary presentation ready to use.
      // now let's ntop it, after pton.
      inet_ntop(AF_INET, &(sa.sin_addr), ip4, INET_ADDRSTRLEN);
      std::cout << std::format("[-] The ipv4 is: {}\n", ip4);
      // getnameinfo((struct sockaddr *)&sa, sizeof(sa), host, sizeof (host),
      // service, sizeof(service), 0);
      if (int hn = getnameinfo((struct sockaddr *)&sa, sizeof(sa), host,
                               sizeof(host), nullptr, 0, NI_NAMEREQD) == 0) {
        std::cout << "[+] hostname of ip adress: " << host << '\n';
      } else {
        std::cout << "[D] could not resolve hostname: " << gai_strerror(hn)
                  << '\n';
      }
      if (int sn = getnameinfo((struct sockaddr *)&sa, sizeof(sa), nullptr, 0,
                               service, sizeof(service), 0) == 0) {
        std::cout << "[+] service of ip adress: " << service << '\n';
      } else {
        std::cout << "[D] could not resolve service addr: " << gai_strerror(sn)
                  << '\n';
      }
    } else {
      throw ip;
    }
  } catch (int err) {
    std::cout << "invalid ip adress.\n";
  }
  std::cout << "[+] Host Info: \n";
  char *hostname[256];
  int host = gethostname(*hostname, sizeof(hostname));
  if (host == 0) {
    std::cout << "[+] Hostname: " << *hostname << '\n';
  } else {
    std::cout << std::strerror(errno) << '\n';
  }

  return 0;
}
