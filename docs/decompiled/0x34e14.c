// sub_34E14 @ 0x34e14 size 0x31
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34E14(_BYTE *a1, unsigned __int8 a2, int a3)
{
  if ( a1[82] == a2 )
    a1[194] = a3;
  if ( a1[89] == a2 )
    a1[195] = a3;
  return funcs_34E3B[a2](a3, (int)a1);
}

