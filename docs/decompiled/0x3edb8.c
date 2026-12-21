// sub_3EDB8 @ 0x3edb8 size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3EDB8(unsigned __int16 a1, char a2)
{
  _BYTE *v2; // eax
  _BYTE *v3; // edx

  v2 = sub_3ED7A()[a1];
  v3[316] = *v2;
  v3[318] = v2[1];
  v3[327] = a2;
  return a2;
}

