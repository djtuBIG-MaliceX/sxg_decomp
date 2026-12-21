// sub_3AC10 @ 0x3ac10 size 0x45
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_3AC10(int this)
{
  int result; // eax
  __int16 v2; // dx

  result = *(_DWORD *)(this + 224);
  v2 = 0;
  *(_BYTE *)(this + 202) = 1;
  if ( result != 0 )
  {
    do
    {
      if ( *(_BYTE *)(result + 8) != 0 && *(_BYTE *)(result + 134) == 0 )
      {
        *(_BYTE *)(result + 135) |= 1u;
        v2 = 1;
      }
      result = *(_DWORD *)(result + 40);
    }
    while ( result != 0 );
    if ( v2 != 0 && *(_BYTE *)(this + 5) == 0 )
      *(_BYTE *)(this + 218) |= 2u;
  }
  return result;
}

