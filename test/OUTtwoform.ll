; ModuleID = '../buffer/Ass4/twoform.ll'
source_filename = "../buffer/Ass4/twofor.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@__const.main.a = private unnamed_addr constant [5 x i32] [i32 1, i32 2, i32 3, i32 4, i32 5], align 16
@.str = private unnamed_addr constant [5 x i8] c"%d- \00", align 1, !dbg !0

; Function Attrs: noinline nounwind uwtable
define dso_local i32 @main() #0 !dbg !17 {
  %1 = alloca [5 x i32], align 16
  call void @llvm.dbg.declare(metadata ptr %1, metadata !22, metadata !DIExpression()), !dbg !24
  call void @llvm.memcpy.p0.p0.i64(ptr align 16 %1, ptr align 16 @__const.main.a, i64 20, i1 false), !dbg !24
  call void @llvm.dbg.value(metadata i32 0, metadata !25, metadata !DIExpression()), !dbg !27
  br label %2, !dbg !28

2:                                                ; preds = %8, %0
  %.011 = phi i32 [ 4, %0 ], [ %9, %8 ]
  call void @llvm.dbg.value(metadata i32 %.011, metadata !25, metadata !DIExpression()), !dbg !27
  %3 = sub nsw i32 %.011, 1, !dbg !29
  %4 = sext i32 %3 to i64, !dbg !29
  %5 = getelementptr inbounds [5 x i32], ptr %1, i64 0, i64 %4, !dbg !29
  %6 = load i32, ptr %5, align 4, !dbg !29
  %7 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %6), !dbg !31
  br label %8, !dbg !31

8:                                                ; preds = %2
  %9 = add nsw i32 %.011, -1, !dbg !32
  call void @llvm.dbg.value(metadata i32 %9, metadata !25, metadata !DIExpression()), !dbg !27
  %10 = icmp sge i32 %9, 0, !dbg !33
  br i1 %10, label %2, label %11, !dbg !28, !llvm.loop !34

11:                                               ; preds = %8
  call void @llvm.dbg.value(metadata i32 5, metadata !37, metadata !DIExpression()), !dbg !39
  br label %12, !dbg !40

12:                                               ; preds = %18, %11
  %.02 = phi i32 [ -1, %11 ], [ %19, %18 ]
  call void @llvm.dbg.value(metadata i32 %.02, metadata !37, metadata !DIExpression()), !dbg !39
  %13 = sub nsw i32 %.02, 1, !dbg !41
  %14 = sext i32 %13 to i64, !dbg !41
  %15 = getelementptr inbounds [5 x i32], ptr %1, i64 0, i64 %14, !dbg !41
  %16 = load i32, ptr %15, align 4, !dbg !41
  %17 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %16), !dbg !43
  br label %18, !dbg !43

18:                                               ; preds = %12
  %19 = add nsw i32 %.02, 1, !dbg !44
  call void @llvm.dbg.value(metadata i32 %19, metadata !37, metadata !DIExpression()), !dbg !39
  %20 = icmp slt i32 %19, 5, !dbg !45
  br i1 %20, label %12, label %21, !dbg !40, !llvm.loop !46

21:                                               ; preds = %18
  ret i32 0, !dbg !48
}

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare void @llvm.dbg.declare(metadata, metadata, metadata) #1

; Function Attrs: nocallback nofree nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias nocapture writeonly, ptr noalias nocapture readonly, i64, i1 immarg) #2

declare i32 @printf(ptr noundef, ...) #3

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare void @llvm.dbg.value(metadata, metadata, metadata) #1

attributes #0 = { noinline nounwind uwtable "frame-pointer"="all" "min-legal-vector-width"="0" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }
attributes #1 = { nocallback nofree nosync nounwind speculatable willreturn memory(none) }
attributes #2 = { nocallback nofree nounwind willreturn memory(argmem: readwrite) }
attributes #3 = { "frame-pointer"="all" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="x86-64" "target-features"="+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87" "tune-cpu"="generic" }

!llvm.dbg.cu = !{!7}
!llvm.module.flags = !{!9, !10, !11, !12, !13, !14, !15}
!llvm.ident = !{!16}

!0 = !DIGlobalVariableExpression(var: !1, expr: !DIExpression())
!1 = distinct !DIGlobalVariable(scope: null, file: !2, line: 7, type: !3, isLocal: true, isDefinition: true)
!2 = !DIFile(filename: "../buffer/Ass4/twofor.c", directory: "/home/cri/Documents/ACE/llvm17/llvm-project/build", checksumkind: CSK_MD5, checksum: "a2a148470a6a4a64ef2ee49dea62d7e1")
!3 = !DICompositeType(tag: DW_TAG_array_type, baseType: !4, size: 40, elements: !5)
!4 = !DIBasicType(name: "char", size: 8, encoding: DW_ATE_signed_char)
!5 = !{!6}
!6 = !DISubrange(count: 5)
!7 = distinct !DICompileUnit(language: DW_LANG_C11, file: !2, producer: "clang version 18.0.0 (https://github.com/llvm/llvm-project.git b4b35a5d2b4ee26bf79b8a92715dd200f3f9cc49)", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, globals: !8, splitDebugInlining: false, nameTableKind: None)
!8 = !{!0}
!9 = !{i32 7, !"Dwarf Version", i32 5}
!10 = !{i32 2, !"Debug Info Version", i32 3}
!11 = !{i32 1, !"wchar_size", i32 4}
!12 = !{i32 8, !"PIC Level", i32 2}
!13 = !{i32 7, !"PIE Level", i32 2}
!14 = !{i32 7, !"uwtable", i32 2}
!15 = !{i32 7, !"frame-pointer", i32 2}
!16 = !{!"clang version 18.0.0 (https://github.com/llvm/llvm-project.git b4b35a5d2b4ee26bf79b8a92715dd200f3f9cc49)"}
!17 = distinct !DISubprogram(name: "main", scope: !2, file: !2, line: 3, type: !18, scopeLine: 3, spFlags: DISPFlagDefinition, unit: !7, retainedNodes: !21)
!18 = !DISubroutineType(types: !19)
!19 = !{!20}
!20 = !DIBasicType(name: "int", size: 32, encoding: DW_ATE_signed)
!21 = !{}
!22 = !DILocalVariable(name: "a", scope: !17, file: !2, line: 5, type: !23)
!23 = !DICompositeType(tag: DW_TAG_array_type, baseType: !20, size: 160, elements: !5)
!24 = !DILocation(line: 5, column: 7, scope: !17)
!25 = !DILocalVariable(name: "i", scope: !26, file: !2, line: 6, type: !20)
!26 = distinct !DILexicalBlock(scope: !17, file: !2, line: 6, column: 3)
!27 = !DILocation(line: 0, scope: !26)
!28 = !DILocation(line: 6, column: 3, scope: !26)
!29 = !DILocation(line: 7, column: 20, scope: !30)
!30 = distinct !DILexicalBlock(scope: !26, file: !2, line: 6, column: 3)
!31 = !DILocation(line: 7, column: 5, scope: !30)
!32 = !DILocation(line: 6, column: 27, scope: !30)
!33 = !DILocation(line: 6, column: 21, scope: !30)
!34 = distinct !{!34, !28, !35, !36}
!35 = !DILocation(line: 7, column: 24, scope: !26)
!36 = !{!"llvm.loop.mustprogress"}
!37 = !DILocalVariable(name: "i", scope: !38, file: !2, line: 9, type: !20)
!38 = distinct !DILexicalBlock(scope: !17, file: !2, line: 9, column: 3)
!39 = !DILocation(line: 0, scope: !38)
!40 = !DILocation(line: 9, column: 3, scope: !38)
!41 = !DILocation(line: 10, column: 20, scope: !42)
!42 = distinct !DILexicalBlock(scope: !38, file: !2, line: 9, column: 3)
!43 = !DILocation(line: 10, column: 5, scope: !42)
!44 = !DILocation(line: 9, column: 28, scope: !42)
!45 = !DILocation(line: 9, column: 21, scope: !42)
!46 = distinct !{!46, !40, !47, !36}
!47 = !DILocation(line: 10, column: 24, scope: !38)
!48 = !DILocation(line: 12, column: 3, scope: !17)
