// sub_39A19 @ 0x39a19 size 0x7b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_39A19()
{
  char *v0; // esi
  int i; // ebx
  bool v2; // al

  byte_CF1E0 = 1;
  dword_E8A04 = 2;
  sub_399BD(4);
  sub_39692();
  sub_3410A();
  sub_32DEB();
  v0 = &byte_CF2C8;
  for ( i = 64; i != 0; --i )
  {
    v2 = *(v0 - 97) == 0;
    v0[1] = 0;
    *v0 = v2 + 120;
    sub_32293((int)(v0 - 104), 0);
    sub_39D8F(0, v0 - 104);
    sub_39DDD(64, v0 - 104);
    v0 += 288;
  }
  sub_3CDCE(4);
  sub_3CE06(2);
  return sub_37932();
}

