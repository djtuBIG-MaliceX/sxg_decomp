// sub_3431F @ 0x3431f size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3431F(int a1)
{
  int result; // eax

  *(_WORD *)(a1 + 278) = 63;
  for ( result = *(_DWORD *)(a1 + 224); result != 0; result = *(_DWORD *)(result + 40) )
    *(_BYTE *)(result + 14) |= 7u;
  return result;
}

