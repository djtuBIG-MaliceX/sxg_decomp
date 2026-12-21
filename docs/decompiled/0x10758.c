// sub_10758 @ 0x10758 size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10758(_DWORD *this, int a2, int a3)
{
  unsigned int v3; // eax
  _DWORD *v4; // edx

  v3 = 0;
  v4 = this + 732;
  do
  {
    if ( *((unsigned __int8 *)this + v3 + 3932) == a2 )
      *v4 = a3;
    ++v3;
    ++v4;
  }
  while ( v3 < 0x10 );
  return 0;
}

