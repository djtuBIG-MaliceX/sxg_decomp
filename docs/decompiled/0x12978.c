// sub_12978 @ 0x12978 size 0xd5
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char **__fastcall sub_12978(_DWORD *a1)
{
  bool v2; // zf
  int v3; // eax
  int v4; // eax
  char **result; // eax
  int v6; // edi
  int v7; // eax
  char **v8; // ecx

  v2 = a1[47] == 0;
  *(a1 - 1) = &off_40974;
  *a1 = &off_40964;
  if ( !v2 )
    nullsub_1((int)(a1 + 39));
  v3 = a1[8];
  if ( v3 != 0 )
  {
    (*(void (__cdecl **)(_DWORD))(*(_DWORD *)v3 + 8))(a1[8]);
    a1[8] = 0;
  }
  v4 = a1[7];
  if ( v4 != 0 )
  {
    (*(void (__cdecl **)(_DWORD))(*(_DWORD *)v4 + 8))(a1[7]);
    a1[7] = 0;
  }
  result = (char **)a1[4];
  if ( result != nullptr )
  {
    sub_12274(result + 6);
    v6 = a1[4];
    v7 = *(_DWORD *)(v6 + 20) != 0 ? *(_DWORD *)(v6 + 20) - 16 : 0;
    if ( v7 != 0 )
    {
      while ( (_DWORD *)v7 != a1 - 1 )
      {
        v7 = *(_DWORD *)(v7 + 16) != 0 ? *(_DWORD *)(v7 + 16) - 16 : 0;
        if ( v7 == 0 )
          goto LABEL_13;
      }
      *(_DWORD *)(v6 + 20) = sub_104CC(*(_DWORD **)(v6 + 20), v7 != 0 ? (_DWORD *)(v7 + 16) : nullptr);
    }
LABEL_13:
    *(_BYTE *)(a1[4] + 56) = 0;
    sub_12288((PRKMUTEX)(a1[4] + 24));
    result = (char **)(*(int (__cdecl **)(_DWORD))(*(_DWORD *)a1[4] + 8))(a1[4]);
  }
  v8 = (char **)a1[9];
  if ( v8 != nullptr )
    result = ULI::`scalar deleting destructor'(v8, 1);
  *(a1 != (_DWORD *)4 ? a1 : nullptr) = &off_41968;
  return result;
}

