#include <stdio.h>

int main(void)
{
	unsigned char	a[4] = {0x12, 0x34, 0xAB, 0xCD};
		// a[0] が先頭（小さいアドレス），a[3] が末尾（大きいアドレス）
	int		*p;
	int		i;

	p = (int *)a;
		// 配列 a（unsigned char 型）の先頭アドレス a（unsigned char * 型）を
		// int 型データのアドレス（int * 型）とみなす

	// 1 byte ずつ表示（メモリ上の並び順）
	for (i = 0; i < 4; i++) {
		printf(" %02X", a[i]);
	}
	printf("\n");

	// 4 byte まとめて int 型として表示
	printf("%X\n", *p);

	// 判定
	if (*p == 0x1234ABCD) {
		printf("ビッグエンディアン\n");
			// 先頭のバイト a[0] が上位
	} else if (*p == (int)0xCDAB3412) {
		printf("リトルエンディアン\n");
			// 先頭のバイト a[0] が下位
	} else {
		printf("不明\n");
	}

	return (0);
}
