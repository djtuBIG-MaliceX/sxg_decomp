// sub_3F0AC @ 0x3f0ac size 0x287
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F0AC(unsigned __int8 a1, unsigned __int8 a2)
{
  int v2; // edi
  int result; // eax
  __int16 *v4; // esi
  int v5; // ecx
  __int16 *v6; // eax
  int n; // edx
  int v8; // ecx
  __int16 *v9; // eax
  int m; // edx
  int v11; // ecx
  __int16 *v12; // eax
  int k; // edx
  int v14; // ecx
  __int16 *v15; // eax
  int ii; // edx
  int jj; // ebx
  __int16 *v18; // esi
  int v19; // ecx
  __int16 *v20; // eax
  int i; // edx
  int j; // ebx
  __int16 *v23; // esi
  int v24; // ecx
  __int16 *v25; // eax
  int kk; // edx
  int mm; // ebx

  if ( a2 < 0xFCu )
  {
    if ( a1 != 0 )
    {
      if ( a1 == 1 )
      {
        return sub_31A11((_BYTE *)0xF, (a2 << 16) + (unsigned __int16)word_F48A0[a2]);
      }
      else if ( a1 == 2 )
      {
        return sub_31A11((_BYTE *)0x10, (a2 << 16) + (unsigned __int16)word_F48C0[a2]);
      }
      else
      {
        result = a1 - 3;
        if ( a1 == 3 )
        {
          sub_31A11((_BYTE *)0x11, (a2 << 16) + *((unsigned __int16 *)&dword_F48E0 + a2));
          return sub_3F783(a2);
        }
      }
    }
    else
    {
      return sub_31A11((_BYTE *)0xE, (a2 << 16) + (unsigned __int16)word_F4880[a2]);
    }
  }
  else
  {
    v2 = 0;
    if ( a1 != 0 )
    {
      if ( a1 == 1 )
      {
        v18 = word_F48A0;
        if ( (a2 & 1) != 0 )
        {
          v19 = 0;
          v20 = word_F48A0;
          for ( i = 16; i != 0; --i )
            *v20++ = word_542F8[16 * (unsigned __int8)byte_F467A + v19++];
          sub_31A11((_BYTE *)0xB, (unsigned __int8)byte_F467A << 16);
        }
        for ( j = 16; j != 0; --j )
        {
          result = sub_31A11((_BYTE *)0xF, v2 + (unsigned __int16)*v18++);
          v2 += (int)&_ImageBase;
        }
      }
      else if ( a1 == 2 )
      {
        v4 = word_F48C0;
        if ( (a2 & 1) != 0 )
        {
          if ( byte_F4678 != 0 )
          {
            switch ( byte_F4678 )
            {
              case 1:
                v11 = 0;
                v12 = word_F48C0;
                for ( k = 16; k != 0; --k )
                  *v12++ = word_54878[16 * (unsigned __int8)byte_F467B + v11++];
                break;
              case 2:
                v8 = 0;
                v9 = word_F48C0;
                for ( m = 16; m != 0; --m )
                  *v9++ = word_548D8[16 * (unsigned __int8)byte_F467B + v8++];
                break;
              case 3:
                v5 = 0;
                v6 = word_F48C0;
                for ( n = 16; n != 0; --n )
                  *v6++ = word_549F8[16 * (unsigned __int8)byte_F467B + v5++];
                break;
              default:
                break;
            }
          }
          else
          {
            v14 = 0;
            v15 = word_F48C0;
            for ( ii = 16; ii != 0; --ii )
              *v15++ = word_54598[16 * (unsigned __int8)byte_F467B + v14++];
          }
          word_F4904 = word_F48D2;
        }
        sub_31A11((_BYTE *)0xC, (unsigned __int8)byte_F467B + ((unsigned __int8)byte_F4678 << 8));
        if ( word_F48F2 == 1 )
          word_F48D2 = 127;
        for ( jj = 16; jj != 0; --jj )
        {
          result = sub_31A11((_BYTE *)0x10, v2 + (unsigned __int16)*v4++);
          v2 += (int)&_ImageBase;
        }
      }
      else
      {
        result = a1 - 3;
        if ( a1 == 3 )
          return sub_31A11((_BYTE *)0x11, a2 << 16);
      }
    }
    else
    {
      v23 = word_F4880;
      if ( (a2 & 1) != 0 )
      {
        v24 = 0;
        v25 = word_F4880;
        for ( kk = 16; kk != 0; --kk )
          *v25++ = word_54098[16 * (unsigned __int8)byte_F4679 + v24++];
        sub_31A11((_BYTE *)0xA, (unsigned __int8)byte_F4679 << 24);
      }
      for ( mm = 16; mm != 0; --mm )
      {
        result = sub_31A11((_BYTE *)0xE, v2 + (unsigned __int16)*v23++);
        v2 += (int)&_ImageBase;
      }
    }
  }
  return result;
}

