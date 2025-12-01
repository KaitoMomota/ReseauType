#ifndef LOGGER_HPP_
#define LOGGER_HPP_

#include <chrono>
#include <iostream>
#include <ostream>
#include <format>

#define LOG std::cout << "[R-Type Network] [" << std::format("{:%d/%m/%Y %H:%M:%S}", floor<std::chrono::milliseconds>(std::chrono::system_clock::now())) << "] [*] "

#define LOG_ERR std::cerr << "[R-Type Network] [" << std::format("{:%d/%m/%Y %H:%M:%S}", floor<std::chrono::milliseconds>(std::chrono::system_clock::now())) << "] [!] "


#define DEBUG LOG_ERR << __func__ << " - " << __FILE__        \
    << ":" << __LINE__ << std::endl;

#endif /* !LOGGER_HPP_ */
