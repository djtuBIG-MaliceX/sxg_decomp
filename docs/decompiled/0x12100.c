// sub_12100 @ 0x12100 size 0xa4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_12100(int this, int *a2, int a3, int a4)
{
  int v5; // eax
  int *i; // ebx
  unsigned int v7; // eax
  int **v8; // ecx
  int *j; // esi
  int v10; // esi
  struct _KMUTANT *Mutex; // [esp+Ch] [ebp-4h]

  Mutex = (struct _KMUTANT *)(this + 256);
  sub_12274((PVOID)(this + 256));
  v5 = 0;
  while ( 2 )
  {
    for ( i = *(int **)(this + 4 * v5); i != nullptr; i = (int *)*i )
    {
      if ( i == a2 )
      {
        *(_DWORD *)(this + 4 * v5) = sub_104CC(*(_DWORD **)(this + 4 * v5), i);
        ULI::`scalar deleting destructor'((int **)i, 1);
LABEL_11:
        v10 = 0;
        goto LABEL_17;
      }
    }
    if ( (unsigned int)++v5 < 0x1F )
      continue;
    break;
  }
  v7 = 0;
  v8 = (int **)(this + 124);
  while ( 2 )
  {
    for ( j = *v8; j != nullptr; j = (int *)*j )
    {
      if ( j == a2 )
      {
        *(_DWORD *)(this + 4 * v7 + 124) = sub_104CC(*(_DWORD **)(this + 4 * v7 + 124), j);
        j[4] = a4;
        j[3] = a3;
        sub_11BC0((int)j);
        goto LABEL_11;
      }
    }
    ++v7;
    ++v8;
    if ( v7 < 0x1F )
      continue;
    break;
  }
  v10 = -2147467259;
LABEL_17:
  sub_12288(Mutex);
  return v10;
}

