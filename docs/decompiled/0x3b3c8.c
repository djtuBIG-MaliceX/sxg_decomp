// sub_3B3C8 @ 0x3b3c8 size 0x4d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3B3C8(int a1)
{
  char result; // al
  char v3; // [esp+Ch] [ebp+8h]

  sub_3B18F(a1);
  sub_3CDAB(a1 + 256, *(_DWORD *)(a1 + 280), *(unsigned __int8 *)(a1 + 324));
  (*(void (__stdcall **)(int))(*(_DWORD *)(a1 + 276) + 4))(a1);
  v3 = *(_BYTE *)(a1 + 327);
  result = v3;
  if ( v3 != 0 )
    return sub_32DCF(v3);
  return result;
}

