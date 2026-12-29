#include <stdio.h>
#include <limits.h>
#include <math.h>

// value の下位 bits ビットを 2 進数で表示する
void print_bin(unsigned int value, int bits)
{
	int	i;

	for (i = bits - 1; i >= 0; i--) {
		printf("%d", (value >> i) & 1);
		if (i % 4 == 0 && i != 0) {
			printf("_");	// 4 ビットごとに区切る
		}
	}
}

// 実験 1：char x = 0 に 16 を 64 回加算
void exp_char_add(void)
{
	char	x = 0;
	char	old;
	int	i;

	printf("=== 実験 1: char x = 0 に 16 を加算 (範囲 %d 〜 %d) ===\n",
		CHAR_MIN, CHAR_MAX);
	printf("  回    10進  16進  2進\n");
	for (i = 1; i <= 64; i++) {
		old = x;
		x = x + 16;
		printf("%4d %7d  0x%02X  ", i, x, (unsigned char)x);
		print_bin((unsigned char)x, 8);
		if (x < old) {
			printf("  <-- オーバフロー! %d + 16 = %d", old, x);
		}
		printf("\n");
	}
	printf("\n");
}

// 実験 2：int x = 0 に 0x10000000 を 64 回加算
void exp_int_add(void)
{
	int	x = 0;
	int	old;
	int	i;

	printf("=== 実験 2: int x = 0 に 0x10000000 を加算 (範囲 %d 〜 %d) ===\n",
		INT_MIN, INT_MAX);
	printf("  回         10進        16進\n");
	for (i = 1; i <= 64; i++) {
		old = x;
		x = x + 0x10000000;
		printf("%4d %12d  0x%08X", i, x, (unsigned int)x);
		if (x < old) {
			printf("  <-- オーバフロー! 正 -> 負");
		}
		printf("\n");
	}
	printf("\n");
}

// 実験 3：int x = 1 に 16 を 64 回乗算
void exp_int_mul(void)
{
	int	x = 1;
	int	old;
	int	i;

	printf("=== 実験 3: int x = 1 に 16 を乗算 ===\n");
	printf("  回         10進        16進\n");
	for (i = 1; i <= 64; i++) {
		old = x;
		x = x * 16;
		printf("%4d %12d  0x%08X", i, x, (unsigned int)x);
		if (old != 0 && x / 16 != old) {
			printf("  <-- オーバフロー! 1 が左端からはみ出した");
		}
		printf("\n");
	}
	printf("\n");
}

// 実験 4：double x = 1.0 に 256.0 を 256 回乗算
void exp_double_mul(void)
{
	double	x = 1.0e+0;
	double	old;
	int	i;

	printf("=== 実験 4: double x = 1.0 に 256.0 を乗算 ===\n");
	for (i = 1; i <= 256; i++) {
		old = x;
		x = x * 256.0;
		printf("%4d  %g", i, x);
		if (isinf(x) && !isinf(old)) {
			printf("  <-- オーバフロー! 無限大 (inf) になった");
		}
		printf("\n");
	}

	// inf から元に戻せるか？
	printf("inf / 256.0 = %g  (割っても戻らない)\n", x / 256.0);
	printf("inf - inf   = %g  (非数 NaN: Not a Number)\n", x - x);
	printf("\n");
}

// 実験 5：double x = 1.0 を 256.0 で割り続ける（アンダフロー）
void exp_double_div(void)
{
	double	x = 1.0e+0;
	int	i;

	printf("=== 実験 5 (おまけ): double x = 1.0 を 256.0 で除算 ===\n");
	for (i = 1; x != 0.0; i++) {
		x = x / 256.0;
		printf("%4d  %g", i, x);
		if (x == 0.0) {
			printf("  <-- アンダフロー! 0 になった");
		}
		printf("\n");
	}
	printf("\n");
}

// 実験 6：x + 1 > x は常に真か？
void exp_compare(void)
{
	int	x = INT_MAX;
	int	y;

	y = x + 1;
	printf("=== 実験 6 (おまけ): x = INT_MAX のとき x + 1 > x は？ ===\n");
	printf("x     = %d\n", x);
	printf("x + 1 = %d\n", y);
	printf("x + 1 > x の結果 = %d  (1: 真，0: 偽)\n", y > x);
	printf("\n");
}

int main(void)
{
	exp_char_add();
	exp_int_add();
	exp_int_mul();
	exp_double_mul();
	exp_double_div();
	exp_compare();

	return (0);
}
