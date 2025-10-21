#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include <iostream>
#include <functional>
#include <vector>

// Define a server type that uses Asio for networking and has no TLS (encryption).
typedef websocketpp::server<websocketpp::config::asio> server;

// Define a type for message pointers for convenience.
typedef server::message_ptr message_ptr;

// This handler is called when a message is received from a client.
void on_message(server* s, websocketpp::connection_hdl hdl, message_ptr msg) {
    // Log the received message.
    std::cout << "Received message: " << msg->get_payload() << std::endl;

    try {
        // Echo the message back to the client who sent it.
        s->send(hdl, msg->get_payload(), msg->get_opcode());
    } catch (const websocketpp::lib::error_code& e) {
        std::cout << "Echo failed because: " << e
                  << " (" << e.message() << ")" << std::endl;
    }
}

// This handler is called when a new client connects.
void on_open(websocketpp::connection_hdl hdl) {
    std::cout << "Client connected." << std::endl;
}

// This handler is called when a client disconnects.
void on_close(websocketpp::connection_hdl hdl) {
    std::cout << "Client disconnected." << std::endl;
}

// This handler is called during the handshake process. It's responsible for
// validating the connection and negotiating subprotocols.
bool on_validate(server* s, websocketpp::connection_hdl hdl) {
    // Get a pointer to the connection object
    server::connection_ptr con = s->get_con_from_hdl(hdl);

    // Get the list of subprotocols requested by the client
    const std::vector<std::string>& subprotocols = con->get_requested_subprotocols();

    // Check if the client requested the "stomp" subprotocol
    for (const auto& subprotocol : subprotocols) {
        if (subprotocol == "stomp") {
            // If found, select it as the active subprotocol.
            con->select_subprotocol("stomp");
            std::cout << "Client negotiated 'stomp' subprotocol." << std::endl;
            // Return true to accept the connection
            return true;
        }
    }

    // If the "stomp" subprotocol was not found, you can choose to reject the
    // connection. For this example, we'll log it and still allow the connection
    // to proceed without a subprotocol.
    std::cout << "Client did not request 'stomp' subprotocol. Connecting without one." << std::endl;
    return true;
}

int main() {
    // Create the server endpoint.
    server echo_server;

    try {
        // Set logging to be minimal (only errors and unusual events).
        echo_server.set_access_channels(websocketpp::log::alevel::none);
        echo_server.clear_access_channels(websocketpp::log::alevel::frame_payload);

        // Initialize Asio.
        echo_server.init_asio();

        // Set the validation handler to negotiate subprotocols.
        echo_server.set_validate_handler(std::bind(&on_validate, &echo_server, std::placeholders::_1));

        // Set the message handler using std::bind.
        // `_1` and `_2` are placeholders for the connection handle and message pointer.
        echo_server.set_message_handler(std::bind(&on_message, &echo_server, std::placeholders::_1, std::placeholders::_2));
        
        // Set handlers for client connect and disconnect events.
        echo_server.set_open_handler(&on_open);
        echo_server.set_close_handler(&on_close);

        // Listen on port 9002.
        uint16_t port = 9002;
        echo_server.listen(port);
        std::cout << "Server listening on port " << port << std::endl;

        // Start accepting incoming connections.
        echo_server.start_accept();

        // Start the Asio event loop. This will block until the server is stopped.
        echo_server.run();
    } catch (websocketpp::exception const & e) {
        std::cout << "WebSocket++ exception: " << e.what() << std::endl;
    } catch (std::exception const & e) {
        std::cout << "Standard exception: " << e.what() << std::endl;
    }

    return 0;
}
