// sub_3F514 @ 0x3f514 size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3F514(int a1)
{
  unsigned __int8 v1; // bl
  unsigned __int16 v2; // ax
  char v3; // al

  if ( byte_CF1E0 != 0 )
  {
    v1 = *(_BYTE *)(a1 + 1);
    HIBYTE(v2) = v1;
    LOBYTE(v2) = *(_BYTE *)(a1 + 2);
    v3 = sub_2FA54(*(_BYTE *)(a1 + 220), *(unsigned __int8 *)(a1 + 3) | (v2 << 8));
    *(_BYTE *)(a1 + 284) = v3;
    if ( v1 >= 0x60u && v1 <= 0x6Fu && v3 != 0 )
      *(_DWORD *)(a1 + 232) = sub_3F468(0x50u, 0, 0);
  }
}

