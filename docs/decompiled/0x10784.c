// sub_10784 @ 0x10784 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10784(_DWORD *this, int a2, _DWORD *a3)
{
  int v3; // eax

  v3 = 0;
  while ( *((unsigned __int8 *)this + v3 + 3932) != a2 )
  {
    if ( (unsigned int)++v3 >= 0x10 )
      return 0;
  }
  *a3 = *(this + v3 + 732);
  return 0;
}

