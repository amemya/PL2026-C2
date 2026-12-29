#include <stdio.h>

int main(void)
{
	unsigned int	src;	// 変換前の値
	unsigned int	dst;	// 変換後の値
	unsigned char	*p;	// src を 1 byte ずつ見るためのポインタ
	unsigned char	*q;	// dst を 1 byte ずつ見るためのポインタ
	int		i;
	int		n = sizeof(int);	// int 型のバイト数（4）

	p = (unsigned char *)&src;
	q = (unsigned char *)&dst;
		// int 型データのアドレスを
		// バイト列（unsigned char * 型）のアドレスとみなす

	printf("16 進数を入力（終了は Ctrl+D）: ");
	while (scanf("%x", &src) == 1) {
		// バイトの並びを逆順にする
		for (i = 0; i < n; i++) {
			q[i] = p[n - 1 - i];
				// 先頭のバイトを末尾へ，末尾のバイトを先頭へ
		}

		printf("変換前: %08X\n", src);
		printf("変換後: %08X\n", dst);
		printf("16 進数を入力（終了は Ctrl+D）: ");
	}
	printf("\n");

	return (0);
}
