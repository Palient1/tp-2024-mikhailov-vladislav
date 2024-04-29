FROM ubuntu:latest

RUN apt-get update && apt-get install -y git cmake python3 g++ pip

RUN touch /README.md

RUN touch /bin/print_hello && ( echo '#bin/bash' ; echo 'echo Hello world' ) >> /bin/print_hello && chmod +x /bin/print_hello

COPY . /cmake-with-flask
WORKDIR /cmake-with-flask
RUN mkdir build && cd build && cmake .. && make

EXPOSE 8898
RUN pip install FLASK --break-system-packages
CMD ["python3", "app.py", "--port", "8898", "--host", "0.0.0.0"]

RUN useradd devops2024user
USER devops2024user
