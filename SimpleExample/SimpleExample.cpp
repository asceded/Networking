#ifdef _WIN32
#define _WIN32_WINNT 0x0A00
#endif
#define ASIO_STANDALONE
#include <chrono>
#include <asio.hpp>
#include <asio/ts/internet.hpp>
#include <asio/ts/buffer.hpp>
#include <iostream>

std::vector<char> vBuffer(20 * 1024);
void grab_some_data(asio::ip::tcp::socket& socket) {
	socket.async_read_some(
		asio::buffer(
			vBuffer.data(),
			vBuffer.size()
		),
		[&](std::error_code ec, size_t length) {
			if (!ec) {
				std::cout << "\n\nRead: " << length << "bytes\n\n";
				for (int i = 0; i < length; ++i)
					std::cout << vBuffer[i];
				grab_some_data(socket);
			}
		}
	);
}


int main() {
	asio::error_code ec;
	asio::io_context context;
	auto idleWork = asio::make_work_guard(context);
	std::thread thrContext = std::thread([&] { context.run(); });
	asio::ip::tcp::endpoint endpoint(
		asio::ip::make_address("51.38.81.49", ec), 80
	);
	asio::ip::tcp::socket socket(context);
	socket.connect(endpoint, ec);
	if (!ec) std::cout << "Connected!" << std::endl;
	else std::cerr << "Failed to connect: " 
		           << ec.message() << std::endl;

	grab_some_data(socket);
	if (socket.is_open()) {
		std::string request =
			"GET /index.html HTTP/1.1\r\n"
			"Host: example.com\r\n"
			"Connection: close\r\n\r\n";
		socket.write_some(asio::buffer(
			request.data(), 
			request.size()
		), ec); 
		using namespace std::chrono_literals;
		std::this_thread::sleep_for(20000ms);
#if 0
		socket.wait(socket.wait_read);

		size_t bytes = socket.available();
		std::cout << "Bytes available: " << bytes << std::endl;
		if (bytes > 0) {
			std::vector<char> vBuffer(bytes);
			socket.read_some(asio::buffer(
				vBuffer.data(), 
				vBuffer.size()
			), ec);
			for (auto c : vBuffer) std::cout << c;
		}
#endif
	}
	idleWork.reset();
	context.stop();
	thrContext.join();
	return 0;
}