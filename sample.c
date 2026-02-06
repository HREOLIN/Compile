/* 简单的计算程序 */
int add(int a, int b) {
    return a + b;
}

int multiply(int x, int y) {
    int result = x * y;
    return result;
}

int main() {
    int x = 10;
    int y = 20;
    int sum = add(x, y);
    int product = multiply(x, y);
    return sum;
}
