# Learning CPP - building HTTP from scratch from TCP

## Build project

### create build/

```bash
cmake -S . -B build
```

### compile project

```bash
cmake --build build -j$(nproc)
```

## Run tests

```bash
./build/unit_tests
```

## Run project

```bash
./build/app
```

## Run TCP server

```bash
printf "Hello World\n" | nc -v localhost -w 1 42069"
```
