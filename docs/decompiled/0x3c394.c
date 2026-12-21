// sub_3C394 @ 0x3c394 size 0x95
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3C394(int a1, int a2)
{
  int v2; // ebx
  char v3; // al
  int v4; // edx
  int v5; // ecx
  char v6; // al
  char v7; // al
  char v8; // al
  char result; // al

  v2 = *(_DWORD *)(a1 + 36);
  if ( *(_BYTE *)(a1 + 5) == 0 || *(_BYTE *)(a1 + 139) != 0 )
  {
    v3 = sub_31505(*(_DWORD *)(v2 + 232), *(_BYTE *)(a1 + 127), *(_BYTE *)(a2 + 69));
    byte_F45C7 = sub_3C1E1(v5, v4, v2, v3);
    byte_F45CA = sub_3C239(*(_BYTE *)(a2 + 70), a1);
    v6 = sub_3154A(*(_DWORD *)(*(_DWORD *)(a1 + 36) + 232), *(_BYTE *)(a1 + 126), *(_BYTE *)(a2 + 71));
    v7 = sub_3C272(a1, v6);
    *(_BYTE *)(a1 + 105) = v7;
    *(_BYTE *)(a1 + 111) = v7;
  }
  v8 = sub_3C2CC(a1, *(_BYTE *)(a2 + 72));
  *(_BYTE *)(a1 + 110) = v8;
  *(_BYTE *)(a1 + 107) = v8;
  result = byte_F45C7;
  *(_BYTE *)(a1 + 108) = byte_F45C7;
  return result;
}

