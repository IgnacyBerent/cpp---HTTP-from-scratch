# Learning CPP - building HTTP from scratch from TCP

## Build project

```bash
cmake --build build
```

## Run project

```bash
./build/app
```

## Run TCP server

```bash
printf "Hello World\n" | nc -v localhost -w 1 42069"
```
