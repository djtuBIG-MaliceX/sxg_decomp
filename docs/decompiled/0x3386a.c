// sub_3386A @ 0x3386a size 0x3e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_3386A(char a1, int a2, unsigned __int8 a3)
{
  int result; // eax

  if ( byte_CF1E0 == 1 && a3 >= 0xDu && a3 <= 0x5Bu && *(_BYTE *)(a2 + 7) > 1u )
  {
    if ( (unsigned __int8)a1 < 0x38u )
      a1 = 56;
    result = *(_DWORD *)(a2 + 244) + 16 * (a3 - 13);
    *(_BYTE *)(result + 15) = a1;
    *(_BYTE *)(result + 14) = a1;
  }
  return result;
}

