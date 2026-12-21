// sub_3B5BB @ 0x3b5bb size 0xbf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3B5BB(int a1)
{
  __int16 v1; // ax
  char v2; // cl
  char v3; // al
  int (__stdcall *v4)(int); // eax

  LOBYTE(v1) = *(_BYTE *)(a1 + 303);
  switch ( (_BYTE)v1 )
  {
    case 0:
      *(_BYTE *)(a1 + 306) = *(_BYTE *)(a1 + 313);
LABEL_3:
      *(_BYTE *)(a1 + 311) += *(_BYTE *)(a1 + 312);
      LOBYTE(v1) = v1 + 1;
      *(_BYTE *)(a1 + 303) = v1;
      return v1;
    case 1:
      v2 = *(_BYTE *)(a1 + 313);
      *(_BYTE *)(a1 + 308) = v2;
      *(_BYTE *)(a1 + 307) = v2;
      goto LABEL_3;
    case 2:
      v3 = *(_BYTE *)(a1 + 313);
      *(_BYTE *)(a1 + 309) = v3;
      *(_BYTE *)(a1 + 310) = v3;
      *(_BYTE *)(a1 + 311) += *(_BYTE *)(a1 + 312);
      *(_DWORD *)(a1 + 284) = sub_34EBC;
      LOBYTE(v1) = sub_3B537(a1);
      if ( (_BYTE)v1 == 1
        && ((v4 = *(int (__stdcall **)(int))(*(_DWORD *)(a1 + 272) + 4)) == nullptr ? (v1 = 0) : (v1 = v4(a1)), v1 == 1) )
      {
        LOBYTE(v1) = sub_3B487(a1);
        if ( (_BYTE)v1 == 1 )
          *(_DWORD *)(a1 + 284) = sub_3B31F;
      }
      else
      {
        *(_BYTE *)(a1 + 325) = 1;
      }
      break;
    default:
      break;
  }
  return v1;
}

