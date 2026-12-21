// sub_347E9 @ 0x347e9 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_347E9(_BYTE *a1, int a2)
{
  unsigned __int16 v2; // ax
  char result; // al

  HIBYTE(v2) = a1[1];
  LOBYTE(v2) = a1[2];
  result = sub_2FA54(a1[220], (unsigned __int8)a1[3] | (v2 << 8));
  a1[284] = result;
  return result;
}

