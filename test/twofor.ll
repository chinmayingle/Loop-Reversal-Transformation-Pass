; ModuleID = '../buffer/Ass4/twofor.c'
source_filename = "../buffer/Ass4/twofor.c"
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@__const.main.a = private unnamed_addr constant [5 x i32] [i32 1, i32 2, i32 3, i32 4, i32 5], align 16
@.str = private unnamed_addr constant [5 x i8] c"%d- \00", align 1, !dbg !0

; Function Attrs: noinline nounwind uwtable
define dso_local i32 @main() #0 !dbg !17 {
  %1 = alloca i32, align 4
  %2 = alloca [5 x i32], align 16
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  store i32 0, ptr %1, align 4
  call void @llvm.dbg.declare(metadata ptr %2, metadata !22, metadata !DIExpression()), !dbg !24
  call void @llvm.memcpy.p0.p0.i64(ptr align 16 %2, ptr align 16 @__const.main.a, i64 20, i1 false), !dbg !24
  call void @llvm.dbg.declare(metadata ptr %3, metadata !25, metadata !DIExpression()), !dbg !27
  store i32 0, ptr %3, align 4, !dbg !27
  br label %5, !dbg !28

5:                                                ; preds = %14, %0
  %6 = load i32, ptr %3, align 4, !dbg !29
  %7 = icmp slt i32 %6, 5, !dbg !31
  br i1 %7, label %8, label %17, !dbg !32

8:                                                ; preds = %5
  %9 = load i32, ptr %3, align 4, !dbg !33
  %10 = sext i32 %9 to i64, !dbg !34
  %11 = getelementptr inbounds [5 x i32], ptr %2, i64 0, i64 %10, !dbg !34
  %12 = load i32, ptr %11, align 4, !dbg !34
  %13 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %12), !dbg !35
  br label %14, !dbg !35

14:                                               ; preds = %8
  %15 = load i32, ptr %3, align 4, !dbg !36
  %16 = add nsw i32 %15, 1, !dbg !36
  store i32 %16, ptr %3, align 4, !dbg !36
  br label %5, !dbg !37, !llvm.loop !38

17:                                               ; preds = %5
  call void @llvm.dbg.declare(metadata ptr %4, metadata !41, metadata !DIExpression()), !dbg !43
  store i32 5, ptr %4, align 4, !dbg !43
  br label %18, !dbg !44

18:                                               ; preds = %27, %17
  %19 = load i32, ptr %4, align 4, !dbg !45
  %20 = icmp sge i32 %19, 0, !dbg !47
  br i1 %20, label %21, label %30, !dbg !48

21:                                               ; preds = %18
  %22 = load i32, ptr %4, align 4, !dbg !49
  %23 = sext i32 %22 to i64, !dbg !50
  %24 = getelementptr inbounds [5 x i32], ptr %2, i64 0, i64 %23, !dbg !50
  %25 = load i32, ptr %24, align 4, !dbg !50
  %26 = call i32 (ptr, ...) @printf(ptr noundef @.str, i32 noundef %25), !dbg !51
  br label %27, !dbg !51

27:                                               ; preds = %21
  %28 = load i32, ptr %4, align 4, !dbg !52
  %29 = add nsw i32 %28, -1, !dbg !52
  store i32 %29, ptr %4, align 4, !dbg !52
  br label %18, !dbg !53, !llvm.loop !54

30:                                               ; preds = %18
  ret i32 0, !dbg !56
}

; Function Attrs: nocallback nofree nosync nounwind speculatable willreturn memory(none)
declare void @llvm.dbg.declare(metadata, metadata, metadata) #1

; Function Attrs: nocallback nofree nounwind willreturn memory(argmem: readwrite)
declare void @llvm.memcpy.p0.p0.i64(ptr noalias nocapture writeonly, ptr noalias nocapture readonly, i64, i1 immarg) #2

declare i32 @printf(ptr noundef, ...) #3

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
!27 = !DILocation(line: 6, column: 12, scope: !26)
!28 = !DILocation(line: 6, column: 8, scope: !26)
!29 = !DILocation(line: 6, column: 19, scope: !30)
!30 = distinct !DILexicalBlock(scope: !26, file: !2, line: 6, column: 3)
!31 = !DILocation(line: 6, column: 21, scope: !30)
!32 = !DILocation(line: 6, column: 3, scope: !26)
!33 = !DILocation(line: 7, column: 22, scope: !30)
!34 = !DILocation(line: 7, column: 20, scope: !30)
!35 = !DILocation(line: 7, column: 5, scope: !30)
!36 = !DILocation(line: 6, column: 27, scope: !30)
!37 = !DILocation(line: 6, column: 3, scope: !30)
!38 = distinct !{!38, !32, !39, !40}
!39 = !DILocation(line: 7, column: 24, scope: !26)
!40 = !{!"llvm.loop.mustprogress"}
!41 = !DILocalVariable(name: "i", scope: !42, file: !2, line: 9, type: !20)
!42 = distinct !DILexicalBlock(scope: !17, file: !2, line: 9, column: 3)
!43 = !DILocation(line: 9, column: 12, scope: !42)
!44 = !DILocation(line: 9, column: 8, scope: !42)
!45 = !DILocation(line: 9, column: 19, scope: !46)
!46 = distinct !DILexicalBlock(scope: !42, file: !2, line: 9, column: 3)
!47 = !DILocation(line: 9, column: 21, scope: !46)
!48 = !DILocation(line: 9, column: 3, scope: !42)
!49 = !DILocation(line: 10, column: 22, scope: !46)
!50 = !DILocation(line: 10, column: 20, scope: !46)
!51 = !DILocation(line: 10, column: 5, scope: !46)
!52 = !DILocation(line: 9, column: 28, scope: !46)
!53 = !DILocation(line: 9, column: 3, scope: !46)
!54 = distinct !{!54, !48, !55, !40}
!55 = !DILocation(line: 10, column: 24, scope: !42)
!56 = !DILocation(line: 12, column: 3, scope: !17)
