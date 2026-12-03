# J++ Programming Language

J++ is a programming language that I'm making purely for fun. It is heavily
inspired by Java and C++.

## Build And Use

Building the repository:

```shell
cmake -S. -Bbuild
cmake --build build
```

Using commands:

```shell
# compile a J++ file
.\bin\jxxc main.jxx

# disasseble the bytecode
.\bin\jxxd main.jxx.bxx

# run the bytecode
.\bin\jxxvm main.jxx.bxx
```
