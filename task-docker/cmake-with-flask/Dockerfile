FROM ubuntu:latest
RUN apt-get update && apt-get install -y git && apt-get install -y cmake && apt-get install -y python3

RUN touch /README.md
RUN touch /bin/print_hello && ( echo '#bin/bash' ; echo 'echo hello world' ) >> my_file.txt && chmod +x /bin/print_hello
