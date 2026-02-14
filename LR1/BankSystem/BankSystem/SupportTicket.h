class SupportTicket {
private:
    int ticketId;
    std::string message;
    bool isClosed;

public:
    SupportTicket(int id, std::string msg) : ticketId(id), message(msg), isClosed(false) {}

    void close() { isClosed = true; }
};