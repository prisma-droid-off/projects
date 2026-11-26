#include <arpa/inet.h>
#include <cstdio>
#include <cstdlib>
// #include <errno.h>
#include <ios>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <string.h>
#include <string>
#include <sys/select.h>
#include <sys/socket.h>
// #include <thread>
#include <fcntl.h>
#include <fstream>
#include <numeric>
#include <poll.h>
#include <unistd.h>
#include <vector>

using std::string;

struct addrinfo hints, *res;
struct sockaddr_in sa;
struct pollfd pfds[1];

char host[NI_MAXHOST];
char service[NI_MAXSERV];

// 49152-65535 free ports
// ALL PORTS 0 - 65535
// todo: add parameters -m (mode) -t (type default or range)

std::vector<int> ports = {21,   22,    23,   25,   53,   80,  110, 139,
                          143,  161,   389,  443,  445,  587, 993, 995,
                          8880, 31210, 3306, 3389, 5900, 8080};

std::vector<int> rports(65535);

bool isPortOpen(char target[], int ports) {
  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;

  string pstr = std::to_string(ports);
  const char *p2 = pstr.c_str();

  fd_set rfds;
  struct timeval tv;

  tv.tv_sec = 2;
  tv.tv_usec = 0;

  bool isOpen{};
  int gaddrinfo{};
  int sockfd{};
  int status{};

  gaddrinfo = getaddrinfo(target, p2, &hints, &res);
  if (gaddrinfo != 0) {
    perror("getaddrinfo");
    return false;
  }

  sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
  if (sockfd == -1) {
    perror("socket");
    return false;
  }

  fcntl(sockfd, F_SETFL, O_NONBLOCK);

  status = connect(sockfd, res->ai_addr, res->ai_addrlen);
  if (status != -1) {
    std::cout << " error in connect: " << strerror(errno) << '\n';
    // std::cout << res->ai_addr;
    // std::cout << inet_ntop(AF_INET, res->ai_addr, nullptr, res->ai_addrlen);
    return false;
  }

  FD_ZERO(&rfds);
  FD_SET(sockfd, &rfds);

  status = select(sockfd + 1, nullptr, &rfds, nullptr, &tv);
  if (status > 0 && FD_ISSET(sockfd, &rfds)) {
    int so_error = 0;
    socklen_t len = sizeof(so_error);
    if (getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &so_error, &len) == 0 &&
        so_error == 0) {
      isOpen = true;
    }
  } else {
    return false;
  }
  freeaddrinfo(res);
  close(sockfd);
  return isOpen;
}

void bot(char target[], int method, const char speed[]) {
  const std::vector<int> *tgports = nullptr;

  int result{};

  std::iota(rports.begin(), rports.end(), 1);
  if (strcmp(speed, "--all") == 0 || strcmp(speed, "-a") == 0) {
    tgports = &rports;
  } else if (strcmp(speed, "--fast") == 0 || strcmp(speed, "-f") == 0) {
    tgports = &ports;
  }

  switch (method) {
  case 1:
    if (target != nullptr) {
      sa.sin_family = AF_INET;

      if (inet_pton(AF_INET, target, &sa.sin_addr) == 1) {
        // std::cout << "inet_pton: sucess!" << '\n';
      } else {
        //  TODO: handle inteligently DNS to hostname or vice versa
        int dtip = getaddrinfo(target, "80", &hints, &res);
        if (dtip != 0) {
          gai_strerror(errno);
          return;
        } else {
          char dst[INET_ADDRSTRLEN]{}; // INET_ADDRSTRLEN is 16 bytes, plenty
                                       // for IPv4
          string ts = inet_ntop(AF_INET, res->ai_addr, dst, res->ai_addrlen);
          std::cout << ts;
          freeaddrinfo(res);
          return;
        }
      }
    }

    result = getnameinfo((struct sockaddr *)&sa, sizeof(sa), host, sizeof(host),
                         service, sizeof(service), 0);
    if (result == 0) {
      std::cout << "getname host: " << host << '\n';
      std::cout << "service: " << service << '\n';
    } else {
      std::cerr << "getnameinfo: " << gai_strerror(result) << '\n';
    }
    if (target != nullptr && strcmp(speed, "-d") == 0 ||
        strcmp(speed, "--dns") == 0) {
      std::cout << "hi";
    }
    break;
  case 2:
    for (int p : *tgports) {
      // const char *ports = p.c_str();
      sa.sin_port = htons(p);
      std::cout << " testing port: [" << p << "] ...\n";
      if (isPortOpen(target, p)) {
        std::cout << "\e[0;32m [<>] SUCESS on [" << p << "] \e[0m \n";
        std::ofstream sFile("ports.txt", std::ios::app);
        sFile << "Host: " << target << "/" << p << '\n';
        sFile.close();
      } else {
        std::cout << " \e[0;33m[X] PORT NOT OPEN: [" << p << "]\e[0m\n";
      }
    }
    break;
  }
  return;
}

int main(int argc, char *argv[]) {
  // std::thread j1(bot);

  // for (int i = 0; i < 10; i++) {
  //   j1.join();
  // }

  int method = atoi(argv[3]);

  if (argv[2] && argv[1] == nullptr) {
    std::cout << " >_ Simple Port Scanner by @prisma_droid\n";
    std::cout << " >> Usage Flags: {ip} -m --mode {1/2} -{f/a} --fast --all \n";
    std::cout << " [!] you can pass -d or --dns to scan dns instead of ip's in "
                 "mode 1\n";
    std::cout << "  >> modes of scan: \n";
    std::cout << " -- Help: -f 'default array of ports' -a (all) ports. \n";
    std::cout << " -- 1 get ip hostname or vice versa \n";
    std::cout << " -- 2 dns scanner - can scan both dns and ips \n";
    std::cout << " -- eg: 198.13.17.85 --m 1, or 149.248.63.32 --mode 2 -f, "
                 "google.com --mode 2 --all, google.com --mode 1 --dns <- this "
                 "allow to get ip of hostname\n";
    exit(1);
  }
  const char *arg4 = "--fast"; // fast mode by default
  if (argc >= 5) {
    arg4 = argv[4];
  }

  bot(argv[1], method, arg4);

  return 0;
}
