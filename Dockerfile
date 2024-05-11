FROM alpine:latest

RUN apk add cmake clang make git

COPY task-ci /task-ci

ENV ORIGIN=task-ci
ENV GOOGLE_TEST_DIR=googletest

RUN git clone https://github.com/google/googletest.git $ORIGIN/3rdparty/$GOOGLE_TEST_DIR

RUN cmake -S $ORIGIN -B $ORIGIN/build
RUN make -C $ORIGIN/build