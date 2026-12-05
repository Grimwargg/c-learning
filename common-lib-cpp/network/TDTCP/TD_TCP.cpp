#include "TD_TCP.h"
#include <iostream>
#include <chrono>



using boost::asio::ip::tcp;
namespace tdntw
{

    // Method to wait for a connection on a given port with a specified timeout in milliseconds
    int TCP::waitForConnection(unsigned int portNumber, int timeout)
    {
        try
        {
            tcp::acceptor acceptor(m_io_context, tcp::endpoint(tcp::v4(), portNumber));

            if (timeout >= 0)
            {
                // Set the timer if timeout is specified
                m_timer.expires_after(std::chrono::milliseconds(timeout));
                m_timer.async_wait
                ([this, &acceptor](const boost::system::error_code& ec)
                    {
                        if (!ec)
                        {
                            std::cout << "Connection timeout." << '\n';
                            acceptor.close();  // Close acceptor on timeout         
                        }
                    }
                );
            }

            // Asynchronous accept with a timeout
            boost::system::error_code ec;
            acceptor.accept(m_socket, ec); // Accepts the client connection into the socket_
            if (ec)
            {
                std::cerr << "Accept error: " << ec.message() << '\n';
                return -1;
            }

            m_timer.cancel();  // Cancel the timer if connection is accepted
            std::cout << "Client connected on port " << portNumber << '\n';
            return 0;
        }
        catch (std::exception& e)
        {
            std::cerr << "Exception: " << e.what() << '\n';
            return -1;
        }
    }

    // Method to open a connection to a remote IP address and port number
    int TCP::openConnection(const std::string& IP_Address, unsigned int remotePortNumber)
    {
        try
        {
            tcp::resolver resolver(m_io_context);
            //auto endpoints = resolver.resolve(IP_Address, std::to_string(remotePortNumber));
            tcp::resolver::results_type endpoints = resolver.resolve(IP_Address, std::to_string(remotePortNumber));
            boost::asio::connect(m_socket, endpoints);

            std::cout << "Connected to " << IP_Address << " on port " << remotePortNumber << '\n';
            return 0;
        }
        catch (std::exception& e)
        {
            std::cerr << "Connection error: " << e.what() << '\n';
            return -1;
        }
    }

    // Method to send data over the connection
    int TCP::writeData(const std::string& data)
    {
        try
        {
            boost::asio::write(m_socket, boost::asio::buffer(data));
            std::cout << "Data sent: " << data << '\n';
            return 0;
        }
        catch (std::exception& e)
        {
            std::cerr << "Write error: " << e.what() << '\n';
            return -1;
        }
    }

    int TCP::writeData(const std::vector<unsigned char>& data, int noOfBytes)       
    {
        try
        { 
            size_t bytesToWrite = (noOfBytes < 0) ? data.size() : static_cast<std::size_t>(noOfBytes);

            if (bytesToWrite > data.size()) bytesToWrite = data.size(); 

            boost::asio::write(m_socket, boost::asio::buffer(data.data(), bytesToWrite));  
            return 0;      
        }
        catch (std::exception& e)
            {
                std::cerr << "Write error: " << e.what() << std::endl;
                return -1; // Error
            }
    }


    // Method to read data from the connection with a specified timeout in milliseconds
    /*
    std::pair<int, std::string> TD_TCP::readData(size_t numberOfBytes, int timeout)
    {
        try
        {
            std::vector<char> buf(numberOfBytes);
            boost::asio::async_read(m_socket, boost::asio::buffer(buf),
                [this](boost::system::error_code ec, std::size_t length)
                {
                    if (!ec)
                    {
                        m_timer.cancel();  // Cancel the timer if data is read
                    }
                });

            if (timeout >= 0)
            {
                m_timer.expires_after(std::chrono::milliseconds(timeout));
                m_timer.async_wait([this](const boost::system::error_code& ec)
                    {
                        if (!ec)
                        {
                            std::cout << "Read timeout." << '\n';
                            m_socket.close();  // Close socket on timeout
                        }
                    });
            }

            m_io_context.run();  // This will process both timer and async read events

            return { 0, std::string(buf.begin(), buf.end()) };
        }
        catch (std::exception& e)
        {
            std::cerr << "Read error: " << e.what() << '\n';
            return { -1, "" };
        }
    }
    */

    int TCP::readData(std::vector<unsigned char>& data, int numberOfBytes, int timeout, int& responseCount)

    {
        try
        {
            // Prepare the buffer for reading
            if (data.size() < numberOfBytes) data.resize(numberOfBytes); 
            

            // Set the timeout
            boost::asio::steady_timer timer(m_io_context);
            bool timeoutOccurred = false;

            if (timeout > 0)
            {
                timer.expires_after(std::chrono::milliseconds(timeout));
                timer.async_wait([&](const boost::system::error_code& ec)
                    {
                        if (!ec)
                        {
                            timeoutOccurred = true; // Mark that the timeout has occurred
                            m_socket.cancel();      // Cancel ongoing I/O operations 
                        }
                    });
            }
            // Variable to track the response size
            boost::system::error_code ec;
            responseCount = 0;

            boost::asio::async_read(m_socket, boost::asio::buffer(data),
                [&](const boost::system::error_code& error, std::size_t bytesTransferred)
                {
                    ec = error;
                    responseCount = static_cast<int>(bytesTransferred);
                    if (timeout > 0) timer.cancel();    // Cancel the timer once the operation completes       
                });

            // Run the io_context to process asynchronous operations
            m_io_context.run(); 
            m_io_context.restart(); 

            // Handle the results
            if (timeoutOccurred)
            {
                return 1; // Timeout occurred
            }

            if (ec && ec != boost::asio::error::eof)
            {
                std::cerr << "Read error: " << ec.message() << std::endl;
                return -1; // Error occurred
            }

            return 0; // Success
        }
        catch (std::exception& e)
        {
            std::cerr << "Exception: " << e.what() << std::endl;
            return -1; // Exception occurred
        }
        return 0;
    }



    // Method to close the TCP connection
    void TCP::close()
    {
        if (m_socket.is_open())
        {
            boost::system::error_code ec;
            m_socket.close(ec);
            if (ec)
            {
                std::cerr << "Close error: " << ec.message() << '\n';
            }
            else {
                std::cout << "Connection closed." << '\n';
            }
        }
    }
}



