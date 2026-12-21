// sub_30B1F @ 0x30b1f size 0x87
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_30B1F(int a1)
{
  int v1; // eax
  int v2; // esi
  int v3; // eax
  int v4; // esi
  int v5; // eax
  int v6; // esi

  sub_334CA();
  v1 = sub_30BBF(a1);
  v2 = v1;
  if ( v1 != 0 )
  {
    sub_30A37(v1);
    sub_15ED6(*(_DWORD *)(v2 + 8));
    sub_30C82(v2);
    return 0;
  }
  v3 = sub_30EC4(a1);
  v4 = v3;
  if ( v3 != 0 )
  {
    v5 = *(_DWORD *)(v3 + 84);
    if ( (v5 & 0xFF000000) == 0 )
      sub_30A75(v5 & 0xFFFFFF);
    sub_3149E(v4);
    return 0;
  }
  v6 = sub_31B5E(a1);
  if ( v6 != 0 )
  {
    sub_30ABA(*(_DWORD *)(v6 + 772) & 0xFFFFFF);
    sub_31E19(v6);
    return 0;
  }
  return -2147467259;
}

