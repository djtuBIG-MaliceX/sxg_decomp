// sub_3B06F @ 0x3b06f size 0x4f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3B06F(int a1, int a2, _BYTE *a3)
{
  __int16 v3; // ax
  int v4; // ecx
  _BYTE **v5; // edi
  int i; // ebx
  int v7; // esi
  int v8; // eax
  __int16 v10; // [esp+8h] [ebp+8h]

  v3 = sub_3B057(a1);
  v10 = 0;
  if ( v3 > 0 )
  {
    v5 = (_BYTE **)(v4 + 236);
    for ( i = (unsigned __int16)v3; i != 0; --i )
    {
      v7 = (int)*v5;
      if ( sub_3B01D(*v5, a3) )
      {
        v8 = v10++;
        *(_DWORD *)(a2 + 4 * v8) = v7;
      }
      ++v5;
    }
  }
  return v10;
}

