// sub_37170 @ 0x37170 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37170(int a1)
{
  char result; // al
  int v2; // ecx

  result = a1;
  if ( *(_BYTE *)(a1 + 3) != 0 || byte_CF1E0 != 0 || *(_BYTE *)((v2 = *(_DWORD *)(a1 + 36)) + 1) >= 0x40u )
  {
    *(_BYTE *)(a1 + 101) = 14;
    *(_BYTE *)(a1 + 109) = 1;
    byte_CF24D = 0;
  }
  else
  {
    *(_BYTE *)(a1 + 101) = byte_4F518[*(unsigned __int8 *)(v2 + 3)];
    *(_BYTE *)(a1 + 109) = byte_4F598[*(unsigned __int8 *)(v2 + 3)];
    result = byte_4F618[*(unsigned __int8 *)(v2 + 3)];
    byte_CF24D = result;
  }
  return result;
}

