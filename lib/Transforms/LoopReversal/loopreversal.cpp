#include "llvm/IR/LegacyPassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"
#include <iostream>
#include <sstream>
#include <llvm/Transforms/Scalar/LoopRotation.h>

using namespace llvm;
using namespace std;
#define pfel(i) errs() << i << "\n"
#define pf(i) errs() << i
// #define pfel(i) errs() << "" << ""
// #define pf(i) errs() << ""
#define pfvar(i) errs() << "%" << i
#define getnamefo(Si) Si->getPointerOperand()->getName().str()

// macro for print the Value" type of data we get from getoperand() function
#define pfop(operand)                                                          \
  operand->print(llvm::outs());                                                \
  llvm::outs();
#define pfopel(operand)                                                        \
  operand->print(llvm::outs());                                                \
  llvm::outs() << "\n";

namespace {
// int stringToInt(const std::string &str) {
//   if (!isInteger(str)) {
//     // Handle error or return a default value
//     // std::cerr << "Invalid integer string: " << str << std::endl;
//     return 0; // Default value
//   }

//   int intValue;
//   std::istringstream iss(str);
//   iss >> intValue;
//   return intValue;
// }
void iterateME(Instruction *i) {
  unsigned numOperands = i->getNumOperands();

  for (unsigned ii = 0; ii < numOperands; ++ii) {
    Value *operand = i->getOperand(ii);
    // pfel(operand->print());
    pf("\nindex :");
    pfel(ii);
    pf("operand type:");
    pfopel(operand->getType());
    pf("Plain operand :");
    pfopel(operand);
    pfel("----------------------");
  }
}
bool isInteger(const std::string &str) {
  if (str.empty() ||
      ((!isdigit(str[0])) && (str[0] != '-') && (str[0] != '+'))) {
    return false;
  }

  char *p;
  strtol(str.c_str(), &p, 10);

  return (*p == 0);
}
std::string getStringfromVal(Value *i) {
  std::string s;
  raw_string_ostream os(s);
  i->printAsOperand(os, false);
  os.flush();
  std::string instructionSubstr = os.str();
  return instructionSubstr;
}
std::string getresultOperand(Instruction *i) {
  std::string s;
  raw_string_ostream os(s);
  i->printAsOperand(os, false);
  os.flush();
  std::string instructionSubstr = os.str();
  return instructionSubstr;
}
int stringToInt(const std::string &str) {
  if (!isInteger(str)) {
    // Handle error or return a default value
    // std::cerr << "Invalid integer string: " << str << std::endl;
    return 0; // Default value
  }

  int intValue;
  std::istringstream iss(str);
  iss >> intValue;
  return intValue;
}

// void loopBBCnt1(Function &F, FunctionAnalysisManager &FAM) {
//   LoopInfo &LI = FAM.getResult<LoopAnalysis>(F);
//   dbgs() << "Function name: " << F.getName() << "\n";
//   for (Loop *TopLevelLoop : LI) {
//     for (Loop *L : depth_first(TopLevelLoop)) {
//       ++loopNo;
//       unsigned noBB = 0;
//       dbgs() << "\nLoop number: " << loopNo;
//       for (auto *bb : L->getBlocks()) {
//         DEBUG_WITH_TYPE(“debug1”, bb->printAsOperand(dbgs() << ", "));
//         noBB++;
//       }
//       dbgs() << "\nNo. of basic blocks: " << noBB << "\n";
//     }
//   }
//   return false;
// }

void visitor(Function &F, FunctionAnalysisManager &FAM) {
  //   errs() << "Hello from: " << F.getName() << "\n";
  //   errs() << "number of arguments: " << F.arg_size() << "\n";
  LoopInfo &LI = FAM.getResult<LoopAnalysis>(F);
  // ScalarEvolution &SE = getResult<ScalarEvolutionWrapperPass>(F);
  // SE.isSCEVable

  // pfel("Hola i am in LOOP reversal");
  // dbgs() << "Function name: " << F.getName() << "\n";
  // int loopNo = 0;
  // for (Loop *L : LI) {
  //   loopNo++;
  //   int noBB = 0;
  //   Loop::block_iterator   = L->block_begin();
  //   Loop::block_iterator BE = L->block_end();
  //   for (; BI != BE; ++BI)
  //     noBB++;
  //   dbgs() << "\nLoop number: " << loopNo << "\n";
  //   dbgs() << "No. of basic blocks: " << noBB << "\n";
  // }
  // for (Function::iterator bb = F.begin(), e = F.end(); bb != e; bb++) {
  //   for (BasicBlock::iterator i = bb->begin(), i2 = bb->end(); i != i2; i++)
  //   {
  //     pfel(*i);
  //   }
  // }
}

void iterateBasicBlocks2(vector<BasicBlock *> &BBs) {

  for (BasicBlock *BB : BBs) {
    // Do something with each BasicBlock pointer 'BB'
    // For example, you can print its name
    outs() << "BasicBlock: " << BB->getName();
  }
  pfel("\n");
}
std::string getVariableNamefromoperand(Value *i) {
  if (llvm::ConstantInt *constantint = llvm::dyn_cast<llvm::ConstantInt>(i)) {

    // pfel("value is constant");
    int value = constantint->getSExtValue();
    return std::to_string(value);
    ;
    pf(value);
    pf("\n");
  } else {
    // pfel("value is variable!!!");

    // Check if the stored value is an instruction
    if (Instruction *storedInstruction = dyn_cast<Instruction>(i)) {

      // Get the name of the variable from the instruction
      std::string variableName = storedInstruction->getName().str();

      // Print the name of the variable
      return getresultOperand(storedInstruction);
      pfel("HMMMMMMMM" << getresultOperand(storedInstruction));
      pfvar(variableName);
      pf("\n");
      return variableName;
      // outs() << "Variable name: " << variableName << "\n";
    } else {
      // The stored value is not an instruction
      outs() << "Stored value is not an instruction.\n";
    }
  }
}

void iterateBasicBlocksVector(const vector<BasicBlock *> &BBs) {
  for (size_t i = 0; i < BBs.size(); ++i) {
    BasicBlock *BB = BBs[i];
    // Do something with each BasicBlock pointer 'BB'
    // For example, you can print its name
    outs() << "\n\tBasicBlock " << i << ": " << BB->getName() << "\n";
    BB->print(llvm::outs());
  }
}
// int handleLoadStoreInstruction(Instruction *I) {
//     if (!I)
//         return INT_MIN;

//     pfel("INSIDE HANDLE LOAD STORE INSTRICTOPNM\t\t"<<*I);

//     if (LoadInst *LI = dyn_cast<LoadInst>(I)) {
//         Value *PointerOperand = LI->getPointerOperand();
//         errs() << "Load Instruction: Loading value from pointer: " <<
//         *PointerOperand << "\n"; if (IntegerType *IntType =
//         dyn_cast<IntegerType>(PointerOperand->getType())) {
//             // If the loaded value is an integer, print the integer value
//             if (IntType->getBitWidth() == 32) {
//                 if (ConstantInt *CI = dyn_cast<ConstantInt>(PointerOperand))
//                 {
//                     int value = CI->getSExtValue();
//                     errs() << "Loaded Integer Value: " << value << "\n";
//                     return value;
//                 }
//             }
//         } else {
//             // If the loaded value is not an integer, handle it as an
//             instruction return
//             handleLoadStoreInstruction(dyn_cast<Instruction>(PointerOperand));
//         }
//     } else if (StoreInst *SI = dyn_cast<StoreInst>(I)) {
//         Value *StoredValue = SI->getValueOperand();
//         Value *PointerOperand = SI->getPointerOperand();
//         errs() << "Store Instruction: Storing value " << *StoredValue << " to
//         pointer: " << *PointerOperand << "\n"; if
//         (!isa<IntegerType>(StoredValue->getType())) {
//             // If the stored value is not an integer, handle it as an
//             instruction return
//             handleLoadStoreInstruction(dyn_cast<Instruction>(StoredValue));
//         }
//     } else {

//         return INT_MIN;
//         // Handle other instruction types if necessary
//     }
// }
// store i32 5, ptr %4, align 4
//   %19 = load i32, ptr %4, align 4
//   %20 = icmp sge i32 %19, 0
// void processCompareInstructionold(Instruction *I) {
//     // Ensure the instruction is a compare instruction
//     if (CmpInst *CI = dyn_cast<CmpInst>(I)) {
//         iterateME(I);
//         // pfel("OP1:::"<<CI->getOperand(0)->getNameOrAsOperand());
//         // pfel("OP2:::"<<CI->getOperand(1)->getNameOrAsOperand());
//         // // Get the operands of the compare instruction
//         Value *Op1 = CI->getOperand(0);
//         Value *Op2 = CI->getOperand(1);
//         //operands can be an int or an instruction
//         // check if instruction we have to go to definitions
//         pf("Operands are\n");
//         pfopel(Op1);
//         pfopel(Op2);
//         pf("opernads ends");
//         pfel(getVariableNamefromoperand(Op1));
//         pfel(getVariableNamefromoperand(Op2));

//         int iop1,iop2;
//         // iop1=handleLoadStoreInstruction(Op1Inst);;
//         // iop2=handleLoadStoreInstruction(Op2Inst);;

//         // Process the operands recursively if they are instructions
//         if (Instruction *Op1Inst = dyn_cast<Instruction>(Op1)) {
//             iop1=handleLoadStoreInstruction(Op1Inst);
//         }
//         if (Instruction *Op2Inst = dyn_cast<Instruction>(Op2)) {
//             iop2=handleLoadStoreInstruction(Op2Inst);
//         }
//         if(iop1==INT_MIN||iop2==INT_MIN)pf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");

//         // Print the values of the operands
//         errs() << "\nOperand 1: " << iop1 << "\n";
//         errs() << "\nOperand 2: " << iop2 << "\n";
//     }
// }

// void processInstruction(Value *V) {
//     if (Instruction *I = dyn_cast<Instruction>(V)) {
//         // Process the operands recursively if they are instructions
//         for (Use &U : I->operands()) {
//             processInstruction(U.get());
//         }

//         // Handle specific instructions
//         if (LoadInst *LI = dyn_cast<LoadInst>(I)) {
//             Value *PointerOperand = LI->getPointerOperand();
//             errs() << "Load Instruction: Loading value from pointer: " <<
//             *PointerOperand << "\n";
//         } else if (StoreInst *SI = dyn_cast<StoreInst>(I)) {
//             Value *PointerOperand = SI->getPointerOperand();
//             Value *StoredValue = SI->getValueOperand();
//             errs() << "Store Instruction: Storing value " << *StoredValue <<
//             " to pointer: " << *PointerOperand << "\n";
//         } else {
//             // Handle other instruction types
//             errs() << "Instruction: " << *I << "\n";
//         }
//     } else if (ConstantExpr *CE = dyn_cast<ConstantExpr>(V)) {
//         // If the value is a constant expression, process its operands
//         for (Use &U : CE->operands()) {
//             processInstruction(U.get());
//         }
//     } else if (ConstantPointerNull *CPN = dyn_cast<ConstantPointerNull>(V)) {
//         // Handle the case of a constant pointer null
//         errs() << "Operand: null pointer\n";
//     } else {
//         // Handle other cases, such as constants
//         errs() << "Operand: " << *V << "\n";
//     }
// }

void iterateVectorandSetloopBasicblocks(const vector<BasicBlock *> &BBs,
                                        map<BasicBlock *, bool> &inLoop,
                                        vector<int> &rep) {
  for (size_t i = 0; i < BBs.size(); ++i) {
    BasicBlock *BB = BBs[i];
    inLoop[BB] = true;

    for (Instruction &I : *BB) {
      if (I.getOpcode() == Instruction::ICmp) {
        // handleLoadStoreInstruction(&I);
        // processCompareInstructionold(&I);

        if (ICmpInst *icmpInst = dyn_cast<ICmpInst>(&I)) {

          //         iterateME(&I);
          //         icmpInst->getPredicate();
          //     pf("returned the asedkfasdvsd"<<icmpInst->getPredicate());

          //      switch (icmpInst->getPredicate()) {
          //     case llvm::FCmpInst::FCMP_FALSE:
          //         llvm::outs() << "false";
          //         break;
          //     case llvm::FCmpInst::FCMP_OEQ:
          //         llvm::outs() << "ordered equal";
          //         break;
          //     case llvm::FCmpInst::FCMP_OGT:
          //         llvm::outs() << "ordered greater than";
          //         break;
          //     // Add cases for other predicates as needed
          //     default:
          //         llvm::outs() << "unknown";
          //         break;
          // }
          string resultOperand, stringOp1, stringOp2;

          // resultOperand = (getresultOperand(dyn_cast<Instruction>(ist)));
          stringOp1 = (getVariableNamefromoperand(icmpInst->getOperand(0)));
          stringOp2 = (getVariableNamefromoperand(icmpInst->getOperand(1)));

          //   pf(stringOp1 << "???" << stringOp2);

          if (isInteger(stringOp2)) {
            // int op1 = stringToInt(stringOp1);
            int op2 = stringToInt(stringOp2);
            rep.push_back(op2);
            // pfel("REPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP"
            //      "PP"
            //      "PPPPPPPPPPPPPPPPPPPPPPP"
            //      << i << "-" << rep[i]);
          }
          // icmp sge i32 %19, 0
          //  either one operand is int  for increment
          //  zero operand then need to take another operand for decrement when
          //  comparison is wrt to 0
          // i=0 condition and decrement should be considered

          // Value *op1 = icmpInst->getOperand(0); // First operand
          // Value *op2 = icmpInst->getOperand(1); // Second operand

          // // Get the integer values of the operands if possible
          // ConstantInt *constOp1 = dyn_cast<ConstantInt>(op1);
          // ConstantInt *constOp2 = dyn_cast<ConstantInt>(op2);
        } else {
          rep.push_back(1);
        }
        // if (*constOp1 && *constOp2) {
        //   // Both operands are constants
        //   int op1Value = constOp1->getSExtValue();
        //   int op2Value = constOp2->getSExtValue();
        //   rep[i] = op2Value;
        //   pfel("REPEATRTIENGPIENGINERPGINERGE IS " << rep[i]);
        // }
      }
      // else if (instCounter.find(I.getOpcodeName()) == instCounter.end())
      //   instCounter[I.getOpcodeName()] = 1;
      // else
      //   instCounter[I.getOpcodeName()] += 1;
    }
    // pfel("output for rep");
    // for (int i = 0; i < rep.size(); i++)
    //   pf("-" << rep[i]);

    // Do something with each BasicBlock pointer 'BB'
    // For example, you can print its name
    // outs() << "\n\tBasicBlock " << i << ": " << BB->getName() << "\n";
    // BB->print(llvm::outs());
  }
}
void dfs_cycle(BasicBlock *u, BasicBlock *p, map<BasicBlock *, int> color,
               map<BasicBlock *, BasicBlock *> par, int &cyclenumber,
               vector<vector<BasicBlock *>> *cycles) {
  //   pfel("\n--\n");
  //   u->print(llvm::outs());

  // already (completely) visited vertex.
  if (color[u] == 2) {
    return;
  }

  // seen vertex, but was not completely visited -> cycle detected.
  // backtrack based on parents to find the complete cycle.
  if (color[u] == 1) {
    // pfel("LOOPP DETECTED ");
    vector<BasicBlock *> v;
    cyclenumber++;

    BasicBlock *cur = p;
    v.push_back(cur);

    // backtrack the vertex which are
    // in the current cycle thats found
    while (cur != u) {
      cur = par[cur];
      v.push_back(cur);
    }
    // pfel("\t\tadded Cycle start");
    // iterateBasicBlocksVector(v);

    // pfel("\t\t Cycle end");
    cycles->push_back(v);
    return;
  }
  par[u] = p;

  // partially visited.
  color[u] = 1;

  for (BasicBlock *Succ : successors(u)) {
    // if it has not been visited previously
    // if (Succ == par[u]) {
    //     pf("***visited already\n");
    //   continue;
    // }
    dfs_cycle(Succ, u, color, par, cyclenumber, cycles);
    // if (dfs(Succ)) return true; // Stop DFS traversal if cycle found
  }

  // simple dfs on graph
  // for (BasicBlock* v : graph[u]) {

  // }

  // completely visited.
  color[u] = 2;
}

void iterateCycles(const vector<vector<BasicBlock *>> cycles,
                   map<BasicBlock *, bool> &inLoop, vector<int> &rep) {
  // Iterate over each cycle
  pfel("+++++++++++\t\tCYCLEEEEEEEEEEEEEE" << cycles.size() << "|");

  for (size_t i = 0; i < cycles.size(); ++i) {
    pf("cycle " << i << "\n");
    iterateBasicBlocksVector(cycles[i]);
    iterateVectorandSetloopBasicblocks(cycles[i], inLoop, rep);
    // pf("output for rep+");
    // for (int i = 0; i < rep.size(); i++)
    //   pf("-" << rep[i]);
    // Do something with each BasicBlock pointer 'BB'
    // For example, you can print its name
    // outs() << "BasicBlock " << i << ": " << BB->getName() << "\n";
    // BB->print(llvm::outs());
  }
  //   pfel("+++++++++++\t\tEND" << cycles.size() << "|");
}

void checkcycle(Function &F) {
  vector<vector<BasicBlock *>> cycles;
  // int color[N];
  map<BasicBlock *, int> color;
  // BasicBlock* par[N];
  map<BasicBlock *, BasicBlock *> par;
  map<BasicBlock *, bool> inLoop;
  vector<int> rep;

  // store the numbers of cycle
  int cyclenumber = 0;
  int edges = 6;

  // call DFS to mark the cycles
  BasicBlock &fi = *F.begin();
  dfs_cycle(&fi, NULL, color, par, cyclenumber, &cycles);

  iterateCycles(cycles, inLoop, rep);
  //   pfel("main unctino");

  //   for (int i = 0; i < rep.size(); i++)
  //     pfel(rep[i]);

  // for (auto &i : instCounter) {
  //   dbgs() << i.first << ": " << i.second << "\n";
  // }
  // dbgs() << "\n";

  //   pfel("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@");

  // cycles has all the cycles as list of blocks

  // TerminatorInst *Terminator = fi->getTerminator();

  // // Check if the terminator instruction has successors
  // if (Terminator->getNumSuccessors() > 0) {
  //     // Get the first successor basic block
  //     return ;
  //     dfs_cycle(Terminator->getSuccessor(0), fi, color, par,
  //     cyclenumber,cycles);
  // } else {
  //     // No successor found
  //     return ;
  // }

  // for (BasicBlock &BB : F) {

  // }
  return;
}
int getIterationCode(Instruction *itr) {
  int iterationCount = 0;
  if (isa<ConstantInt>(itr->getOperand(0))) {
    ConstantInt *constantint =
        llvm::dyn_cast<llvm::ConstantInt>(itr->getOperand(0));
    iterationCount = constantint->getSExtValue();
  } else if (isa<ConstantInt>(itr->getOperand(1))) {
    ConstantInt *constantint =
        llvm::dyn_cast<llvm::ConstantInt>(itr->getOperand(1));
    iterationCount = constantint->getSExtValue();
  }
  return iterationCount;
}
int getCount(Loop *L,Function &F, FunctionAnalysisManager &FAM)
{
  int count=0;
  if (PHINode *Pn = L->getCanonicalInductionVariable()) {
    pfel("Induction variable" << *Pn);
    pfel("evolution instruction" << *Pn->getOperand(1));
    Instruction *inst = dyn_cast<Instruction>(Pn->getOperand(1));
    pfel("varibels is " << *inst->getOperand(0));
    Instruction *inst2 = dyn_cast<Instruction>(Pn->getOperand(1));
    pfel("varibels is " << *inst2->getOperand(1));
    Instruction *itr = Pn;
    bool flag = 0;
    while (itr->getParent() == itr->getNextNode()->getParent()) {
      itr = itr->getNextNode();
      if (isa<CmpInst>(itr)) {
        flag = 1;
        break;
      }
    }
    if (flag) {
      pfel("found cmp");
      pfel("cmp instructino" << *itr);
      count = getIterationCode(itr);
    }else
    {
      pfel("NO cmp found");
    }
    // pfel("traversed valuyes is " << *itr);
    // pfel(*Pn->getNextNode());
    
    // pfel("iteration count" << iterationCount);
    // iterationCount+=nestedLoopsIterationCount(NL, iterationcount *iterationCount, ist);
  }else
  {
    pfel("no phi node ");
  }
  return count; 
}
void doChanges(Loop *L, Function &F, FunctionAnalysisManager &FAM)
{
  pfel("In DO");
  ScalarEvolution &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);
  
  std::optional<llvm::Loop::LoopBounds> loopBounds = L->getBounds(SE);
  Value &v=loopBounds->getFinalIVValue();
  Value &initial=loopBounds->getInitialIVValue();
  Instruction &step= loopBounds->getStepInst(); 
  Value *strid=step.getOperand(1);
  
  pfel("step instrcution : "<<step);
  pfel(v<<" -> "<<initial);
  // pfel("okay"<<getStringfromVal(&v));

  int constIntValue=-1;
  int inc=0;
  if (ConstantInt* CI = dyn_cast<ConstantInt>(&v)) {
    // Extract the integer value (signed extension)
    constIntValue = static_cast<int>(CI->getSExtValue());
    }
  
  if (ConstantInt* CI2 = dyn_cast<ConstantInt>(strid)) {
    // Extract the integer value (signed extension)
    inc = static_cast<int>(CI2->getSExtValue());
    }

  //create compare instruction or insert a new compare instruction
  CmpInst * cmpist=L->getLatchCmpInst();
  
  pfel("old compare"<<*cmpist);
  
  cmpist->setPredicate(cmpist->getInversePredicate());
  cmpist->setOperand(1,&initial);

  pfel("NEW compare"<<*cmpist);
  
  //update the step function i++ to i--;
  // Instruction &step2=dyn_cast<Instruction>(step);
  ConstantInt *constantValue = ConstantInt::get(Type::getInt32Ty(F.getContext()), -inc);
  step.setOperand(1,constantValue);
  pfel("New step instruction"<<step);
  // if(step)
  // {
  //   Instruction &step2=dyn_cast<Instruction>(step);
  // ConstantInt *constantValue = ConstantInt::get(Type::getInt32Ty(F.getContext()), -constIntValue);
  // step2.setOperand(1,constantValue);

  // }
  


  //replace all the uses with

  //create new instruction
  // IRBuilder<> Builder(L->getLatchCmpInst()->getParent());
  
  // IRBuilder<> Builder(cmpist->getParent());
  // Builder.SetInsertPoint(cmpist);
  // Instruction * nextInst=cmpist->getNextNonDebugInstruction();
  // ConstantInt *constantValue = ConstantInt::get(Type::getInt32Ty(F.getContext()), constIntValue);
  // CmpInst* clonedcmp=dyn_cast<CmpInst>(cmpist->clone());
  // clonedcmp->setPredicate(cmpist->getInversePredicate());
  // cmpist->insertBefore(clonedcmp);
  // BasicBlock *entry=cmpist->getParent();
  // entry->getInstList().insert(insertionPoint, clonedInstruction);

  // Value *newcmp;
  // int in,fin;
  // newcmp=Builder.CreateCmp(cmpist->getInversePredicate(),
  //   cmpist->getOperand(0),&initial);
  // cmpist->removeFromParent();
  // in=dyn_cast<ConstantInt>(cmpist->getOperand(0))->getSExtValue();
  // fin=dyn_cast<ConstantInt>(initial).getSExtValue();
  // if(ConstantInt *tempconst=dyn_cast<ConstantInt>(cmpist->getOperand(0)))
  // {
  //   //value is initial as in lower
  //   if(in==fin)
  //   {
  //     newcmp=Builder.CreateCmp(cmpist->getInversePredicate(),
  //   &v,cmpist->getOperand(0));

  //   }else
  //   {
  //     newcmp=Builder.CreateCmp(cmpist->getInversePredicate(),
  //   &initial,cmpist->getOperand(0));


  //   }
     
  // }else
  // {
  //    if(dyn_cast<ConstantInt>(cmpist->getOperand(0))->getSExtValue()==
  //   dyn_cast<ConstantInt>(initial).getSExtValue())
  //   {
  //     newcmp=Builder.CreateCmp(cmpist->getInversePredicate(),
  //   &v,cmpist->getOperand(1));

  //   }else
  //   {
  //     newcmp=Builder.CreateCmp(cmpist->getInversePredicate(),
  //   &initial,cmpist->getOperand(1));
  //   }

  // }
  // pfel("new compare"<<*newcmp);
  // cmpist->setPredicate();
  
  // cmpist->setPredicate();
  // IRBuilder<> Builder(F.getContext());
  // Value *newcmpist=Builder.CreateCmp();
  // Builder.CreateICmpEQ(getre)
  // Builder.CreateCmp();
  // Value *newcmpist= Builder.CreateNot(cmpist);
  // pfel("nwe cmp"<<*newcmpist);
  //insert after/b4 the instruction

  // // loopBounds->getFinalIVValue();


  // pfel("OOOOOO"<<*L->getLatchCmpInst());
  // if (loopBounds.hasValue()) {
  //       Value& initialIVValue = bounds->getInitialIVValue();
  //       Instruction& stepInst = bounds->getStepInst();
  //       Value* stepValue = bounds->getStepValue();
  //       Value& finalIVValue = bounds->getFinalIVValue();
  //       ICmpInst::Predicate canonicalPredicate = bounds->getCanonicalPredicate();
  //       Loop::LoopBounds::Direction direction = bounds->getDirection();

  //       // Use the retrieved information as needed.
  //       // ...
  //   }
  
  
  // int count=0;
  PHINode *p=L->getInductionVariable(SE);
  pfel("Node "<<*p);
  IRBuilder<>Builder2(p);
  ConstantInt *constantValue1 = ConstantInt::get(Type::getInt32Ty(F.getContext()), 1);

  Value *newop= Builder2.CreateNSWSub(&v,constantValue1);
  pfel("newp"<<*newop);
  
  p->setIncomingValue(0,newop);
  pfel("NEW Node "<<*p);

  Instruction *newp=dyn_cast<Instruction>(p);
  // int OperandIndex = 0;
  IRBuilder<> Builder3(newp->getNextNonDebugInstruction());
  Value *replaceExp=Builder3.CreateNSWSub(p,constantValue1);
  // Value *replaceExp=Builder2.CreateNSWSub(p,constantValue1);

  for (Use &U : newp->uses()) {
        Instruction *UserInst = cast<Instruction>(U.getUser());
        if(UserInst==&step || UserInst==replaceExp)continue;
        // Value 
        pfel( "User instruction : " << *UserInst << "\n");
        
        UserInst->replaceUsesOfWith(UserInst->getOperand(0),replaceExp);
        // if (UserInst->hasMetadata()) {
        //   if (MDNode *MD = UserInst->getMetadata(0)) {
        //     // Check if the metadata node is a DILocation
        //     if (DILocation *Loc = dyn_cast<DILocation>(MD)) {
        //       // pf(Loc->getLine() << "-");
        //       // footprint.insert(Loc->getLine());
        //     }
        //   }
        // }
      }

  // for (auto *U : newp->operand_values()) {
  //       if (U->get() == Inst->getOperand(OperandIndex)) {
  //           U->dump();
  //       }
  //   }
  
  if (PHINode *Pn = L->getCanonicalInductionVariable()) {
    IRBuilder<>Builder2(Pn);
    pfel("Induction variable" << *Pn);
    pfel("evolution instruction" << *Pn->getOperand(1));
    Instruction *inst = dyn_cast<Instruction>(Pn->getOperand(1));
    pfel("varibels is " << *inst->getOperand(0));
    Instruction *inst2 = dyn_cast<Instruction>(Pn->getOperand(1));
    pfel("varibels is " << *inst2->getOperand(1));
    // Value *temp=ConstantInt::get(Type::getInt32Ty(F.getContext()), 1);
    // Value *newsd=Builder2.CreateNSWSub(Pn,&v);
    Value *newp= Builder2.CreateNSWSub(&v,&initial);
    pfel("newp"<<*newp);
    
    Pn->setIncomingValue(0,newp);

  }else
  {
    pfel("no phi node ");
  }

}
void newcountBB(Loop *L, Function &F, FunctionAnalysisManager &FAM) {
  if (L) // Remember the base case
  {
    int noBB = 0;
    // int count=getCount(L,F,FAM);
    doChanges(L,F,FAM);
    pfel("after");
    // for (auto *bb : L->getBlocks())
    //   {
    //     // if(BBCount.find(bb)==BBCount.end())
    //     //   BBCount[bb]=count;
    //     // else
    //     //   BBCount[bb]*=count;
    //     // noBB++;
    //   }
    dbgs() << "No. of basic blocks: " << noBB << "\n";
    for (auto *NL : *L)
      newcountBB(NL,F,FAM);
  }
}

void newloopBBCnt1(Function &F, FunctionAnalysisManager &FAM) {
  LoopInfo &LI = FAM.getResult<LoopAnalysis>(F);
  dbgs() << "Function name: " << F.getName() << "\n";
  for (Loop *L : LI)
    newcountBB(L,F,FAM);
  // return false;
}
// void visitor(Function &F) {

//   // errs() << "Hello from: " << F.getName() << "\n";
//   // errs() << "number of arguments: " << F.arg_size() << "\n";

// }
struct HelloWorld : PassInfoMixin<HelloWorld> {
  PreservedAnalyses run(Function &F, FunctionAnalysisManager &FAM) {
    // visitor(F, FAM);
    // checkcycle(F);
    newloopBBCnt1(F, FAM);
    return PreservedAnalyses::all();
  }
  static bool isRequired() { return true; }
};
} // namespace
llvm::PassPluginLibraryInfo getLoopReversalPluginInfo() {
  return {LLVM_PLUGIN_API_VERSION, "loop-reversal", LLVM_VERSION_STRING,
          [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name, FunctionPassManager &FPM,
                   ArrayRef<PassBuilder::PipelineElement>) {
                  if (Name == "loop-reversal") {
                    // FPM.addPass(createFunctionToLoopPassAdaptor(LoopRotatePass()));
                    FPM.addPass(createFunctionToLoopPassAdaptor(LoopRotatePass(true,true)));

                    FPM.addPass(HelloWorld());
                    return true;
                  }
                  return false;
                });
          }};
}
extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo
llvmGetPassPluginInfo() {
  return getLoopReversalPluginInfo();
}
