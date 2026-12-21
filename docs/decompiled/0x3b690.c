// sub_3B690 @ 0x3b690 size 0x15c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __userpurge sub_3B690@<al>(int a1, int a2, void (__cdecl *a3)(int), int (__cdecl *a4)(int))
{
  int v4; // ecx
  char v5; // al
  void (__stdcall **v6)(int, int); // eax
  int v7; // ecx
  __int16 v8; // ax
  bool v9; // sf
  bool v10; // zf
  int v12; // [esp+0h] [ebp-4h]

  v4 = *(unsigned __int8 *)(a1 + 298);
  *(_BYTE *)(a1 + 328) = *(_BYTE *)(*(_DWORD *)(a1 + 276) + 9);
  v5 = *(_BYTE *)(a1 + 312);
  *(_BYTE *)(a1 + 311) += v5;
  --*(_WORD *)(a1 + 294);
  *(_BYTE *)(v4 + a1 + 256) = v5;
  ++*(_BYTE *)(a1 + 298);
  *(_BYTE *)(*(unsigned __int8 *)(a1 + 299) + a1 + 260) = *(_BYTE *)(*(_DWORD *)(a1 + 276) + 10);
  *(_BYTE *)(*(unsigned __int8 *)(a1 + 299) + a1 + 264) = *(_BYTE *)(*(_DWORD *)(a1 + 276) + 11);
  v6 = *(void (__stdcall ***)(int, int))(a1 + 276);
  ++*(_BYTE *)(a1 + 299);
  (*v6)(a1, v12);
  if ( (*(_BYTE *)(a1 + 328) & 1) != 0 )
  {
    LOBYTE(v8) = a4(a1);
    *(_DWORD *)(a1 + 276) += 16;
    ++*(_WORD *)(a1 + 292);
    ++*(_BYTE *)(a1 + 324);
  }
  else
  {
    a3(a1);
    v7 = *(_DWORD *)(a1 + 276);
    *(_BYTE *)(a1 + 299) = 0;
    *(_BYTE *)(a1 + 298) = 0;
    LOBYTE(v8) = *(_BYTE *)(v7 + 12) & 0xBF;
    v9 = *(char *)(v7 + 12) < 0;
    *(_BYTE *)(a1 + 315) = v8;
    if ( v9 )
    {
      *(_DWORD *)(a1 + 284) = sub_34EBC;
    }
    else if ( *(_BYTE *)(a1 + 300) != 67
           || *(_BYTE *)(a1 + 323) != 0
           || (LOBYTE(v8) = *(_BYTE *)(v7 + 9) & 0xF0, (_BYTE)v8 == 0xF0) )
    {
      LOBYTE(v8) = a1 + 68;
      *(_DWORD *)(a1 + 280) += *(unsigned __int8 *)(a1 + 324);
      ++*(_WORD *)(a1 + 292);
      ++*(_BYTE *)(a1 + 314);
      v10 = *(_BYTE *)(a1 + 315) == 0;
      *(_DWORD *)(a1 + 276) = v7 + 16;
      *(_BYTE *)(a1 + 324) = 1;
      if ( !v10 )
      {
        v8 = *(unsigned __int8 *)(a1 + 315);
        *(_DWORD *)(a1 + 284) = sub_34ED6;
        *(_DWORD *)(a1 + 288) = sub_3B67A;
        *(_WORD *)(a1 + 296) = v8;
      }
    }
    else
    {
      *(_DWORD *)(a1 + 284) = sub_34EBC;
      *(_BYTE *)(a1 + 325) = 3;
    }
  }
  return v8;
}

