#pragma once
#include <string>

struct RequestLine {
  std::string HttpVersion;
  std::string RequestTarget;
  std::string Method;
};

struct Request {
  RequestLine requestLine;
};
