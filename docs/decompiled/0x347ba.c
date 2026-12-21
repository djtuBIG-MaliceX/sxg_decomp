// sub_347BA @ 0x347ba size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_347BA(int a1)
{
  int v1; // eax
  int v3; // [esp-8h] [ebp-8h]

  v1 = (unsigned __int8)byte_CF1E0 - 1;
  LOWORD(v1) = *(unsigned __int8 *)(a1 + 252);
  v3 = *(_DWORD *)(a1 + 244);
  if ( byte_CF1E0 == 1 )
    return sub_39BAD(v3, v1);
  else
    return sub_39C26(v3, v1);
}

