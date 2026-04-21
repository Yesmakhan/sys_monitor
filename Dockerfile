FROM gcc:latest
COPY . /usr/src/myapp
WORKDIR /usr/src/myapp
RUN g++ -o sys-agent cpp_agent/main.cpp
CMD ["./sys-agent"]