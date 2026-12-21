// sub_390D0 @ 0x390d0 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_390D0()
{
  int v0; // eax
  __int16 *v1; // ecx

  v0 = 0;
  v1 = &word_F4908;
  do
    *v1++ = v0++;
  while ( (unsigned __int16)v0 < 0x200u );
  LOWORD(dword_F4D0C) = 0;
  word_F4D08 = -2;
  LOWORD(dword_F4D10) = 512;
  sub_33409();
  memset(&word_F4D18, 0xFFu, 0x400u);
  word_F5118 = -1;
  return -1;
}

