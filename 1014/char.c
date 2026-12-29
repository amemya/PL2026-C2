#include <stdio.h>

int main(void)
{
	int		data = 0x1234ABCD;
		// 0x12 が上位のバイト，0xCD が下位のバイト
	unsigned char	*p;
	int		i;

	p = (unsigned char *)&data;
		// 変数 data（int 型）のアドレス &data（int * 型）を
		// 文字列（バイト列，unsigned char * 型）のアドレスとみなす

	// 4 byte のまま表示
	printf("%X\n", data);

	// 1 byte ずつ表示
	for (i = 0; i < 4; i++) {
		printf(" %02X", p[i]);
			// p[0] が上位，p[3] が下位
	}
	printf("\n");

	return (0);
}