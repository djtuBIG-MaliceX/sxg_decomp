// __fpclass @ 0x14768 size 0x9a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __cdecl _fpclass(double a1)
{
  int v1; // eax
  int v2; // eax
  int v4; // ecx

  if ( (HIWORD(a1) & 0x7FF0) == 0x7FF0 )
  {
    v1 = _sptype(LODWORD(a1), HIDWORD(a1)) - 1;
    if ( v1 != 0 )
    {
      v2 = v1 - 1;
      if ( v2 == 0 )
        return 4;
      if ( v2 != 1 )
        return 1;
      return 2;
    }
    else
    {
      return 512;
    }
  }
  else
  {
    v4 = HIWORD(a1) & 0x8000;
    if ( (HIWORD(a1) & 0x7FF0) == 0 && ((HIDWORD(a1) & 0xFFFFF) != 0 || LODWORD(a1) != 0) )
    {
      return (HIWORD(a1) & 0x8000) != 0 ? 16 : 128;
    }
    else if ( a1 == 0.0 )
    {
      return v4 != 0 ? 32 : 64;
    }
    else
    {
      return v4 != 0 ? 8 : 256;
    }
  }
}

