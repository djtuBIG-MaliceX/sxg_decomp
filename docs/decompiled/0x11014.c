// sub_11014 @ 0x11014 size 0x71
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11014(char **this)
{
  char *v2; // ecx
  char *v3; // ecx
  char *v4; // ecx

  if ( *(this + 115) != nullptr )
  {
    sub_10C7A(this);
    while ( 1 )
    {
      v2 = *(this + 6);
      if ( v2 == nullptr )
        break;
      *(this + 6) = *(char **)v2;
      *(_DWORD *)v2 = 0;
      sub_10EC4(v2, 1);
    }
    while ( 1 )
    {
      v3 = *(this + 4);
      if ( v3 == nullptr )
        break;
      *(this + 4) = *(char **)v3;
      *(_DWORD *)v3 = 0;
      sub_10EC4(v3, 1);
    }
    while ( 1 )
    {
      v4 = *(this + 5);
      if ( v4 == nullptr )
        break;
      *(this + 5) = *(char **)v4;
      *(_DWORD *)v4 = 0;
      sub_10EC4(v4, 1);
    }
    nullsub_1(this + 107);
  }
  return sub_121A4(this + 32);
}

