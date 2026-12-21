// sub_31648 @ 0x31648 size 0xdc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_31648(int a1)
{
  _DWORD *v2; // eax
  _DWORD *v3; // edi
  int v4; // esi
  int v5; // eax
  _DWORD *v6; // eax
  _DWORD *v7; // ebx
  _WORD *v8; // ebx
  _DWORD *v9; // [esp+0h] [ebp-10h]
  unsigned int v10; // [esp+4h] [ebp-Ch] BYREF
  _DWORD *v11; // [esp+8h] [ebp-8h]
  int v12; // [esp+Ch] [ebp-4h]

  v9 = sub_30CC3();
  if ( v9 == nullptr )
    return -2147467259;
  sub_2FC46(a1, &v10);
  v12 = 0;
  if ( v10 != 0 )
  {
    do
    {
      v2 = sub_30D01();
      v3 = v2;
      if ( v2 == nullptr )
        return -2147467259;
      v2[5] = (_WORD)v12 != 0 ? v11 : nullptr;
      v4 = (unsigned __int16)v12;
      v11 = v2;
      v5 = sub_30193(a1, (unsigned __int16)v12);
      v6 = sub_30BA6(v5);
      v7 = v6;
      if ( v6 == nullptr )
        return -2147467259;
      v3[4] = v6;
      sub_3131F(a1, v3, (int)v6, v4);
      ++*((_WORD *)v7 + 2);
    }
    while ( (unsigned __int16)++v12 < v10 );
  }
  v8 = sub_30CF3();
  if ( v8 == nullptr )
    return -2147467259;
  *(_DWORD *)v8 = v11;
  v8[2] = v12;
  sub_30D0F(a1, (int)v9, (int)v8);
  if ( sub_2FCA6(a1) )
    sub_310B1(a1, (int)v9, (int)v8);
  return (int)v9;
}

