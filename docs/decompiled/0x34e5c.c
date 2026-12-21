// sub_34E5C @ 0x34e5c size 0x60
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34E5C(int a1)
{
  int result; // eax
  __int16 v2; // dx
  __int16 v3; // si

  result = a1;
  if ( *(_BYTE *)(a1 + 323) == 1 )
  {
    *(_WORD *)(a1 + 294) = *(unsigned __int8 *)(a1 + 313);
    *(_BYTE *)(a1 + 323) = 2;
  }
  else if ( *(_BYTE *)(a1 + 323) == 2 )
  {
    *(_BYTE *)(a1 + 311) += *(_BYTE *)(a1 + 312);
    v2 = *(unsigned __int8 *)(a1 + 313);
    v3 = *(_WORD *)(a1 + 294) << 7;
    *(_DWORD *)(a1 + 284) = sub_3B5BB;
    *(_WORD *)(a1 + 294) = v3 + v2;
  }
  return result;
}

