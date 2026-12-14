#include <stdio.h>

void func(void)
{
	char	a[1024*1024];	// ローカルな配列
		// 1024*1024*1B = 1K * 1K * 1B = 1 MB

	printf("%p\n", a);	// 先頭アドレス
	func();	// 終了条件なしで再帰（無限再帰）
		// ...本来なら終了条件が必要
}

int main(void)
{
	func();
	return (0);
}
