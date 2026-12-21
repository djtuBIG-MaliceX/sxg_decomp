// sub_33D9B @ 0x33d9b size 0x1c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33D9B(unsigned __int8 a1, int a2)
{
  int result; // eax

  result = a2;
  if ( *(_BYTE *)(a2 + 56) != 0 )
    *(_BYTE *)(a2 + 192) = a1 >= 0x40u;
  return result;
}

