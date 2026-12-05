#pragma once
#include <boost/asio.hpp>
#include <utility>



namespace tdntw
{
    using boost::asio::ip::tcp;

    class TCP
    {
    private:
        boost::asio::io_context m_io_context;    // Boost.Asio context
        tcp::socket m_socket;                    // Socket for communication
        boost::asio::steady_timer m_timer;       // Timer for handling timeouts
    public:
        // Constructor
        TCP() : m_socket(m_io_context), m_timer(m_io_context) {}

        // Destructor
        ~TCP()
        {
            close();
        }
        // Method to wait for a connection on a given port with a specified timeout in milliseconds
        int waitForConnection(unsigned int portNumber, int timeout);
        // Method to open a connection to a remote IP address and port number
        int openConnection(const std::string& IP_Address, unsigned int remotePortNumber);
        // Method to send data over the connection
        int writeData(const std::string& data);
        // Method to send data over the connection
        int writeData(const std::vector<unsigned char>& data, int noOfBytes = -1);
        // Method to read data from the connection with a specified timeout in milliseconds
        //std::pair<int, std::string> readData(size_t numberOfBytes, int timeout);
        int readData(std::vector<unsigned char>& data, int numberOfBytes, int timeout, int& responseCount);
        // Method to close the TCP connection
        void close();
    };
}

