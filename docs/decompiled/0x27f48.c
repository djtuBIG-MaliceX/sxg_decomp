// sub_27F48 @ 0x27f48 size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __userpurge sub_27F48@<ax>(int a1@<ebx>, char *a2, char a3, unsigned int a4)
{
  int v4; // eax

  LOBYTE(a1) = a3;
  BYTE1(a1) = a3;
  v4 = a1 << 16;
  LOWORD(v4) = a1;
  memset32(a2, v4, a4 >> 2);
  memset(&a2[4 * (a4 >> 2)], a3, a4 & 3);
  return v4;
}

