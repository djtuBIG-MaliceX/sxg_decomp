// sub_3ACEE @ 0x3acee size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3ACEE(unsigned __int8 a1, int a2)
{
  if ( a1 <= 0x3Fu )
    return sub_3AC55(a2);
  else
    return sub_3AC10(a2);
}

