// sub_121A4 @ 0x121a4 size 0x8b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_121A4(_DWORD *this)
{
  int ***v2; // esi
  int i; // ebp
  int **v4; // ecx
  _DWORD **v5; // esi
  int j; // ebp
  _DWORD *v7; // ecx
  _DWORD *v8; // ecx
  int result; // eax

  if ( *(this + 72) != 0 )
  {
    v2 = (int ***)this;
    for ( i = 31; i != 0; --i )
    {
      while ( *v2 != nullptr )
      {
        v4 = *v2;
        *v2 = (int **)**v2;
        *v4 = nullptr;
        ULI::`scalar deleting destructor'(v4, 1);
      }
      ++v2;
    }
    v5 = (_DWORD **)(this + 31);
    for ( j = 31; j != 0; --j )
    {
      while ( *v5 != nullptr )
      {
        v7 = *v5;
        *v5 = (_DWORD *)**v5;
        *v7 = 0;
        sub_11BC0((int)v7);
      }
      ++v5;
    }
    while ( *(this + 62) != 0 )
    {
      v8 = (_DWORD *)*(this + 62);
      if ( v8 != nullptr )
      {
        *(this + 62) = *v8;
        *v8 = 0;
      }
      sub_11BC0((int)v8);
    }
    return nullsub_1(this + 64);
  }
  return result;
}

