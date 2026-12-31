FROM ubuntu:16.04

ENV DEBIAN_FRONTEND=noninteractive
ENV SHELL=/bin/bash

RUN  apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        clang \
        flex \
        bison \
        g++ \
        gawk \
        gcc-multilib \
        g++-multilib \
        gettext \
        git \
        libncurses-dev \
        libssl-dev \
        python3-setuptools \
        rsync \
        swig \
        unzip \
        zlib1g-dev \
        file \
        wget \
        zstd \
        subversion \
        bc \
        vim \
        gcc-4.8 \
        g++-4.8 \
		python	\
		openssl 

RUN ln -sf /usr/bin/python3 /usr/bin/python

RUN update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-4.8 40 \
        --slave /usr/bin/g++ g++ /usr/bin/g++-4.8 \
    && update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-5 50 \
        --slave /usr/bin/g++ g++ /usr/bin/g++-5 \
    && update-alternatives --set gcc /usr/bin/gcc-4.8

WORKDIR /root/r9000
CMD ["/bin/bash"]
