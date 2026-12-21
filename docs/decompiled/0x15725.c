// sub_15725 @ 0x15725 size 0x37
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_15725()
{
  _DWORD *v0; // esi
  _DWORD *v1; // ecx
  int v2; // eax
  bool v3; // zf
  int result; // eax

  v0 = (_DWORD *)dword_5735C;
  do
  {
    v1 = v0;
    v2 = *v0;
    v3 = *v0 == 0;
    v0 = (_DWORD *)v0[1];
    if ( v3 )
    {
      dword_5735C = (int)v0;
      if ( v0 != nullptr )
        *v0 &= v2;
    }
    else
    {
      *(_DWORD *)(v2 + 4) = v0;
      if ( v0 != nullptr )
        *v0 = *v1;
    }
    result = sub_27F17(v1);
  }
  while ( v0 != nullptr );
  return result;
}

