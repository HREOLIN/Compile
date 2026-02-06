#!/bin/bash

# 简单C编译器编译和测试脚本

echo "================================"
echo "Simple C Compiler Build Script"
echo "================================"
echo ""

echo "Step 1: Compiling the C Compiler..."
gcc -Wall -Wextra -g -std=c99 -o compiler main.c lexer.c parser.c codegen.c

if [ $? -eq 0 ]; then
    echo "✓ Compilation successful!"
    echo ""
    
    echo "Step 2: Running with built-in sample..."
    ./compiler
    echo ""
    
    echo "Step 3: Testing with sample.c..."
    ./compiler sample.c
    echo ""
    
    echo "================================"
    echo "Build and test completed!"
    echo "================================"
else
    echo "✗ Compilation failed!"
    exit 1
fi
