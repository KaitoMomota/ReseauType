#ifndef SERVER_HPP_
    #define SERVER_HPP_

    #include <vector>

class Client;

class Server {
    public:
        Server(int port);
        bool up() const;
        bool down() const;
        void loop();
        std::vector<Client> &getClients();
    private:
        int port;
        std::vector<Client> clients;
};

#endif /* !SERVER_HPP_ */
