#!/bin/sh
docker run -it --name r9000-container -v "$(pwd)":/root/r9000 r9000-container
