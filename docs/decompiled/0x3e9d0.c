// sub_3E9D0 @ 0x3e9d0 size 0x49
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E9D0(int a1)
{
  _BYTE *v1; // edx

  if ( sub_3E97E(*(unsigned __int8 *)(a1 + 257) + (*(unsigned __int8 *)(a1 + 256) << 8)) == 0 )
    *(_BYTE *)(a1 + 257) = 0;
  v1[316] = 0;
  v1[327] = 0;
  v1[318] = 2;
  return 2;
}

