#ifndef SERVER_H
#define SERVER_H

#include "http/Router.h"

class Server
{
private:
    int port_;

public:
    explicit Server(int port);

    int start(const Router& router);
};

#endif
