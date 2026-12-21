// sub_1E631 @ 0x1e631 size 0xc9
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1E631(const wchar_t *a1)
{
  __int16 *v1; // ecx
  const wchar_t *v2; // eax
  int v3; // edx
  int result; // eax

  if ( (_BYTE)a1 != 0 )
  {
    if ( (unsigned __int8)a1 == 1 )
    {
      v1 = word_CBB30;
      v2 = (const wchar_t *)((char *)&unk_48A30 + 32 * BYTE1(dword_CB909));
    }
    else if ( (unsigned __int8)a1 == 2 )
    {
      if ( byte_CB908 != 0 )
      {
        switch ( byte_CB908 )
        {
          case 1:
            v2 = (const wchar_t *)((char *)&unk_48FB0 + 32 * BYTE2(dword_CB909));
            break;
          case 2:
            v2 = (const wchar_t *)((char *)&unk_49010 + 32 * BYTE2(dword_CB909));
            break;
          case 3:
            v2 = (const wchar_t *)((char *)&unk_49130 + 32 * BYTE2(dword_CB909));
            break;
          default:
            v2 = a1;
            break;
        }
      }
      else
      {
        v2 = (const wchar_t *)((char *)&unk_48CD0 + 32 * BYTE2(dword_CB909));
      }
      v1 = (__int16 *)&dword_CBB50;
    }
    else
    {
      v1 = (__int16 *)&dword_CBB70;
      v2 = L"@@@@";
    }
  }
  else
  {
    v1 = word_CBB10;
    v2 = (const wchar_t *)((char *)&unk_487D0 + 32 * (unsigned __int8)dword_CB909);
  }
  v3 = 16;
  result = (char *)v2 - (char *)v1;
  do
  {
    *v1 = *(__int16 *)((char *)v1 + result);
    ++v1;
    --v3;
  }
  while ( v3 != 0 );
  return result;
}

