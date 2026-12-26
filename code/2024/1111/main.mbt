/// The stage to be run next.
enum Stages {
  Parse
  Typecheck
  Knf
  KnfOpt
  Closure
  Asm
  Finished
} derive(Show, Eq, Compare)

fn Stages::from_string(s : String) -> Stages? {
  match s {
    "parse" => Some(Stages::Parse)
    "typecheck" => Some(Stages::Typecheck)
    "knf" => Some(Stages::Knf)
    "knf-opt" => Some(Stages::KnfOpt)
    "closure" => Some(Stages::Closure)
    "riscv" => Some(Stages::Asm)
    "finished" => Some(Stages::Finished)
    _ => None
  }
}

fn Stages::next(self : Stages) -> Stages {
  match self {
    Stages::Parse => Stages::Typecheck
    Stages::Typecheck => Stages::Knf
    Stages::Knf => Stages::KnfOpt
    Stages::KnfOpt => Stages::Closure
    Stages::Closure => @util.die("TODO")
    Stages::Asm => Stages::Finished
    Stages::Finished => Stages::Finished
  }
}

struct CompileStatus {
  mut curr_stage : Stages
  end_stage : Stages
  mut source_code : String?
  mut ast : @types.Syntax?
  mut typechecked : @types.Syntax?
  knf_env : @knf.KnfEnv
  mut knf : @knf.Knf?
  mut opt_knf : @knf.Knf?
  mut closure_ir : @closure.Program?
  mut asm : Array[@riscv.AssemblyFunction]?
}

fn CompileStatus::initialize(
  start_stage : Stages,
  end_stage : Stages,
  file : String
) -> CompileStatus! {
  let v = CompileStatus::{
    curr_stage: start_stage,
    end_stage,
    source_code: None,
    ast: None,
    typechecked: None,
    knf_env: @knf.KnfEnv::new(externals()),
    knf: None,
    opt_knf: None,
    closure_ir: None,
    asm: None,
  }
  match start_stage {
    Parse => v.source_code = Some(file)
    Typecheck => v.ast = Some(@types.Syntax::from_json!(@json.parse!(file)))
    Knf => v.typechecked = Some(@types.Syntax::from_json!(@json.parse!(file)))
    KnfOpt => {
      v.knf = Some(@knf.Knf::from_json!(@json.parse!(file)))
      v.knf_env.init_counter_from_existing(v.knf.unwrap())
    }
    Closure => {
      v.opt_knf = Some(@knf.Knf::from_json!(@json.parse!(file)))
      v.knf_env.init_counter_from_existing(v.opt_knf.unwrap())
    }
    _ => fail!("invalid start stage")
  }
  v
}

/// Run the next stage of compilation. Returns true if the compilation is finished.
fn CompileStatus::step(self : CompileStatus) -> Bool {
  if self.curr_stage >= self.end_stage {
    return true
  }
  match self.curr_stage {
    Parse => {
      let source_code = self.source_code.unwrap()
      let parsed = @util.die("TODO: parse")
      self.ast = Some(parsed)
    }
    Typecheck => {
      let typechecked = @util.die("TODO: typecheck")
      self.typechecked = Some(typechecked)
    }
    Knf => {
      let knf = self.knf_env.to_knf(self.typechecked.unwrap())
      self.knf = Some(knf)
    }
    KnfOpt => {
      let knf = self.knf.unwrap()
      // TODO: optimize
      self.opt_knf = Some(knf)
    }
    Closure => {
      let closure_ir = @closure.knf_program_to_closure(
        self.opt_knf.unwrap(),
        Map::from_iter(externals().iter()),
      )
      self.closure_ir = Some(closure_ir)
    }
    Asm => {
      let real_asm = @riscv.emit(@util.die("TODO"))
      self.asm = Some(real_asm)
    }
    Finished => ()
  }
  self.curr_stage = self.curr_stage.next()
  self.curr_stage >= self.end_stage
}

fn CompileStatus::output(self : CompileStatus, json : Bool) -> String {
  if json {
    match self.curr_stage {
      Parse => self.source_code.unwrap()
      Typecheck => @json.stringify(self.ast.unwrap().to_json())
      Knf => @json.stringify(self.typechecked.unwrap().to_json())
      KnfOpt => @json.stringify(self.knf.unwrap().to_json())
      Closure => @json.stringify(self.opt_knf.unwrap().to_json())
      Asm => @util.die("TODO")
      Finished => @riscv.print_functions(self.asm.unwrap())
    }
  } else {
    match self.curr_stage {
      Parse => self.source_code.unwrap()
      Typecheck => self.ast.unwrap().to_string()
      Knf => self.typechecked.unwrap().to_string()
      KnfOpt => self.knf.unwrap().to_string()
      Closure => self.opt_knf.unwrap().to_string()
      Asm => @util.die("TODO")
      Finished => @riscv.print_functions(self.asm.unwrap())
    }
  }
}

fn main {
  let argv = @env.get_args()
  let mut file = None
  let knf_opt_iters = Ref::new(10)
  let knf_opt_inline_threshold = Ref::new(10)

  // Testing directives
  let json = Ref::new(false)
  let start_stage = Ref::new(Stages::Parse)
  let end_stage = Ref::new(Stages::Finished)
  let knf_interpreter = Ref::new(false)
  let closure_interpreter = Ref::new(false)
  let out_file = Ref::new("-")
  let print = Ref::new([])

  // 
  @ArgParser.parse(
    [
      (
        "--start-stage",
        "",
        @ArgParser.String(
          fn(s) {
            match Stages::from_string(s) {
              Some(stage) => start_stage.val = stage
              None => @util.die("Invalid stage")
            }
          },
        ),
        "Start stage",
      ),
      (
        "--end-stage",
        "",
        @ArgParser.String(
          fn(s) {
            match Stages::from_string(s) {
              Some(stage) => end_stage.val = stage
              None => @util.die("Invalid stage")
            }
          },
        ),
        "End stage",
      ),
      (
        "--knf-interpreter",
        "",
        @ArgParser.Set(knf_interpreter),
        "Run with KNF interpreter",
      ),
      (
        "--closure-interpreter",
        "",
        @ArgParser.Set(closure_interpreter),
        "Run with closure interpreter",
      ),
      (
        "--out-file",
        "-o",
        @ArgParser.String(fn(s) { out_file.val = s }),
        "Output file",
      ),
      ("--json", "", @ArgParser.Set(json), "Print results as JSON"),

      // Regular directives
      (
        "--print",
        "",
        @ArgParser.String(fn(s) { print.val = s.split(",").collect() }),
        "",
      ),
      (
        "--knf-opt-iters",
        "N",
        @ArgParser.String(
          fn(s) {
            let i = @strconv.parse_int?(s)
            match i {
              Ok(i) => knf_opt_iters.val = i
              Err(e) => @util.die("Invalid number")
            }
          },
        ),
        "Number of optimization iterations",
      ),
      (
        "--knf-opt-inline-threshold",
        "N",
        @ArgParser.String(
          fn(s) {
            let i = @strconv.parse_int?(s)
            match i {
              Ok(i) => knf_opt_inline_threshold.val = i
              Err(e) => @util.die("Invalid number")
            }
          },
        ),
        "Inline threshold for KNF optimization",
      ),
    ],
    fn(s) {
      if file.is_empty().not() {
        @util.die("multiple files are given")
      }
      file = Some(s)
    },
    "",
    argv,
  )

  // Configure pipeline
  if knf_interpreter.val {
    end_stage.val = Stages::Knf
  }
  if closure_interpreter.val {
    end_stage.val = Stages::Closure
  }
  let stages_to_print = print.val.map(
    fn(s) {
      match Stages::from_string(s) {
        Some(stage) => stage
        None => @util.die("Invalid stage to print: \{s}")
      }
    },
  )

  // Input
  let file = if file.is_empty() {
    @util.die("no input file provided")
  } else {
    file.unwrap()
  }
  let contents = @fs.read_to_string(file)

  // Compilation
  let status = match
    CompileStatus::initialize?(start_stage.val, end_stage.val.next(), contents) {
    Ok(status) => status
    Err(e) => {
      println(e)
      @util.die("Initialization error")
    }
  }

  // Run stages
  while true {
    let stg = status.curr_stage
    let stop = status.step()
    if stages_to_print.contains(stg) {
      println("Stage: \{stg}")
      println(status.output(json.val))
    }
    if stop {
      break
    }
  }

  // Output
  if knf_interpreter.val {
    let knfi = @knf_eval.KnfInterpreter::new()
    add_interpreter_fns(knfi)
    match knfi.eval_full?(status.knf.unwrap()) {
      Ok(_) => ()
      Err(Failure(e)) => {
        println(e)
        @util.die("KNF interpreter error")
      }
    }
  } else if closure_interpreter.val {
    let clsi = @closure_eval.ClosureInterpreter::new()
    add_closure_interpreter_fns(clsi)
    match clsi.eval_full?(status.closure_ir.unwrap()) {
      Ok(_) => ()
      Err(Failure(e)) => {
        println(e)
        @util.die("Closure interpreter error")
      }
    }
  } else {
    let out_string = status.output(json.val)
    if out_file.val == "-" {
      println(out_string)
    } else {
      @fs.write_to_string(out_file.val, out_string)
    }
  }
}

pub enum Expr {
  Cst(Int)
  Add(Expr, Expr)
  Mul(Expr, Expr)
  Var(String)
  Let(String, Expr, Expr)
}

// -------------- Tiny Language 2 --------------
pub type Env @immut/list.T[Int]

pub type Cenv @immut/list.T[String]

pub enum ExprNameless {
  Cst(Int)
  Add(ExprNameless, ExprNameless)
  Mul(ExprNameless, ExprNameless)
  Var(Int)
  Let(ExprNameless, ExprNameless)
}

pub fn index[T : Eq](l : @immut/list.T[T], v : T, ~acc : Int = 0) -> Int? {
  match l {
    Nil => None
    Cons(x, xs) => if x == v { Some(acc) } else { index(xs, v, acc=acc + 1) }
  }
}

pub fn comp(e : Expr, cenv : Cenv) -> ExprNameless {
  match e {
    Cst(i) => Cst(i)
    Add(a, b) => Add(comp(a, cenv), comp(b, cenv))
    Mul(a, b) => Mul(comp(a, cenv), comp(b, cenv))
    Var(x) => Var(index(cenv.0, x).unwrap())
    Let(x, e1, e2) => Let(comp(e1, cenv), comp(e2, Cons(x, cenv.0)))
  }
}

pub fn eval(e : ExprNameless, env : Env) -> Int {
  match e {
    Cst(i) => i
    Add(a, b) => eval(a, env) + eval(b, env)
    Mul(a, b) => eval(a, env) * eval(b, env)
    Var(n) => env.0.nth(n).unwrap()
    Let(e1, e2) => eval(e2, Cons(eval(e1, env), env.0))
  }
}
// ---------------------------------------------

// -------------- Tiny Langauge 1 --------------
pub type EnvTL1 @immut/list.T[(String, Int)]

pub fn assoc[K : Eq, V](key : K, assoc_lst : @immut/list.T[(K, V)]) -> V? {
  match assoc_lst {
    Nil => None
    Cons((k, v), xs) => if k == key { Some(v) } else { assoc(key, xs) }
  }
}

pub fn eval_tl1(expr : Expr, env : EnvTL1) -> Int {
  match (expr, env) {
    (Cst(i), _) => i
    (Add(a, b), _) => eval_tl1(a, env) + eval_tl1(b, env)
    (Mul(a, b), _) => eval_tl1(a, env) * eval_tl1(b, env)
    (Var(x), EnvTL1(env)) => assoc(x, env).unwrap()
    (Let(x, e1, e2), EnvTL1(env)) =>
      eval_tl1(e2, Cons((x, eval_tl1(e1, env)), env))
  }
}
// ---------------------------------------------

// -------------- Stack Machine --------------
pub enum Instr {
  Cst(Int)
  Add
  Mul
  Var(Int)
  Pop
  Swap
}

pub type Instrs @immut/list.T[Instr]

pub type Operand Int

pub type Stack @immut/list.T[Operand]

pub fn eval_stack_machine(instrs : Instrs, stk : Stack) -> Int {
  match (instrs.0, stk.0) {
    (Cons(Cst(i), rest), _) => eval_stack_machine(rest, Cons(i, stk.0))
    (Cons(Add, rest), Cons(Operand(a), Cons(Operand(b), stk))) =>
      eval_stack_machine(rest, Cons(a + b, stk))
    (Cons(Mul, rest), Cons(Operand(a), Cons(Operand(b), stk))) =>
      eval_stack_machine(rest, Cons(a * b, stk))
    (Nil, Cons(Operand(a), _)) => a
    _ => abort("Matched none")
  }
}
// ---------------------------------------------

struct Context {
  str : String
  mut offset : Int
  array : Array[Token]
}

fn lex(context : Context) -> Unit {
  let { offset, str, array } = context
  if offset >= str.length() {
    return
  }
  match str[offset] {
    '+' => {
      array.push(Add)
      context.offset += 1
      lex(context)
    }
    '-' => {
      array.push(Sub)
      context.offset += 1
      lex(context)
    }
    '*' => {
      array.push(Mul)
      context.offset += 1
      lex(context)
    }
    '/' => {
      array.push(Div)
      context.offset += 1
      lex(context)
    }
    '(' => {
      array.push(LParen)
      context.offset += 1
      lex(context)
    }
    ')' => {
      array.push(RParen)
      context.offset += 1
      lex(context)
    }
    ' ' | '\n' | '\t' | '\r' => {
      context.offset += 1
      lex(context)
    }
    ch => if ch >= '0' && ch <= '9' { lex_number(context) } else { panic() }
  }
}

fn lex_number(context : Context) -> Unit {
  let { offset, str, .. } = context
  let number = "\{str[offset]}"
  context.offset += 1
  lex_number_rest(context, number)
}

fn lex_number_rest(context : Context, number : String) -> Unit {
  let { offset, str, array } = context
  if offset >= str.length() {
    array.push(Number(@strconv.parse_int?(number).unwrap()))
    return
  }
  let ch = str[offset]
  if ch >= '0' && ch <= '9' {
    context.offset += 1
    lex_number_rest(context, number + ch.to_string())
  } else {
    array.push(Number(@strconv.parse_int?(number).unwrap()))
    lex(context)
  }
}

test {
  let array = []
  lex({ str: "-10123 -+ - 523 103 (5))", offset: 0, array })
  inspect!(
    array,
    content="[Sub, Number(10123), Sub, Add, Sub, Number(523), Number(103), LParen, Number(5), RParen, RParen]",
  )
}

enum Token {
  Number(Int)
  LParen
  RParen
  Add
  Sub
  Mul
  Div
} derive(Show)

enum Expression {
  Number(Int)
  Plus(Expression, Expression)
  Minus(Expression, Expression)
  Multiply(Expression, Expression)
  Divide(Expression, Expression)
} derive(Show)

type Parser[V] (ArrayView[Token]) -> (V, ArrayView[Token])?

fn parse[V](
  self : Parser[V],
  tokens : ArrayView[Token]
) -> (V, ArrayView[Token])? {
  (self._)(tokens)
}

fn ptoken(predicate : (Token) -> Bool) -> Parser[Token] {
  fn {
    [hd, .. as tl] => if predicate(hd) { Some((hd, tl)) } else { None }
    [] => None
  }
}

fn map[I, O](self : Parser[I], f : (I) -> O) -> Parser[O] {
  fn {
    input =>
      match self.parse(input) {
        Some((token, rest)) => Some((f(token), rest))
        None => None
      }
  }
}

fn and[V1, V2](self : Parser[V1], parser2 : Parser[V2]) -> Parser[(V1, V2)] {
  fn {
    input =>
      self
      .parse(input)
      .bind(
        fn {
          (value, rest) =>
            parser2
            .parse(rest)
            .map(fn { (value2, rest2) => ((value, value2), rest2) })
        },
      )
  }
}

fn or[Value](self : Parser[Value], parser2 : Parser[Value]) -> Parser[Value] {
  fn {
    input =>
      match self.parse(input) {
        None => parser2.parse(input)
        Some(_) as result => result
      }
  }
}

fn many[Value : Show](self : Parser[Value]) -> Parser[Array[Value]] {
  fn(input) {
    let cumul = []
    let mut rest = input
    println("Many")
    println(input)
    println(self.parse(input))
    loop self.parse(input) {
      None => Some((cumul, rest))
      Some((v, rest_)) => {
        println("Many")
        println(rest_)
        println(self.parse(rest_))
        cumul.push(v)
        rest = rest_
        continue self.parse(rest_)
      }
    }
  }
}

fn Parser::ref[Value](ref : Ref[Parser[Value]]) -> Parser[Value] {
  fn(input) { ref.val.parse(input) }
}

let lparen : Parser[Token] = ptoken(
  fn {
    LParen => true
    _ => false
  },
)

let rparen : Parser[Token] = ptoken(
  fn {
    RParen => true
    _ => false
  },
)

let number : Parser[Expression] = ptoken(
  fn {
    Token::Number(_) => true
    _ => false
  },
).map(fn { Number(value) => Expression::Number(value) })

// 定义互递归函数
// atomic = Value / "(" expression ")"
fn atomic(tokens : ArrayView[Token]) -> (Expression, ArrayView[Token])? {
  lparen
  .and(
    expression, // 引用函数
  )
  .and(rparen)
  .map(fn { ((_, expr), _) => expr })
  .or(number)
  .parse(tokens)
}

fn combine(tokens : ArrayView[Token]) -> (Expression, ArrayView[Token])? {
  Parser(atomic)
  .and(
    ptoken(
      fn {
        Mul | Div => true
        _ => false
      },
    )
    .and(atomic)
    .many(),
  )
  .map(
    fn {
      (e, list) => {
        println("fold: \{e} \{list}")
        list.fold(
          init=e,
          fn {
            e, (Mul, expr) => Multiply(e, expr)
            e, (_, expr) => Divide(e, expr)
          },
        )
      }
    },
  )
  .parse(tokens)
}

fn expression(tokens : ArrayView[Token]) -> (Expression, ArrayView[Token])? {
  Parser(combine)
  .and(
    ptoken(
      fn {
        Add | Sub => true
        _ => false
      },
    )
    .and(combine)
    .many(),
  )
  .map(
    fn {
      (e, list) => {
        let result = list.fold(
          init=e,
          fn {
            e, (Add, expr) => Plus(e, expr)
            e, (_, expr) => Minus(e, expr)
          },
        )
        println("fold: \{e} \{list} -> \{result}")
        result
      }
    },
  )
  .parse(tokens)
}

let parser : Parser[Expression] = Parser(expression)

test {
  let input = "1 + 2 - 3"
  let tokens = []
  lex({ str: input, offset: 0, array: tokens })
  inspect!(tokens, content="[Number(1), Add, Number(2), Sub, Number(3)]")
  let (expr, _) = parser.parse(tokens[:]).unwrap()
  inspect!(expr, content="Minus(Plus(Number(1), Number(2)), Number(3))")
  let input = "1 + 2 * 3 - 6"
  let tokens = []
  lex({ str: input, offset: 0, array: tokens })
  inspect!(
    tokens,
    content="[Number(1), Add, Number(2), Mul, Number(3), Sub, Number(6)]",
  )
  let (expr, _) = parser.parse(tokens[:]).unwrap()
  inspect!(
    expr,
    content="Minus(Plus(Number(1), Multiply(Number(2), Number(3))), Number(6))",
  )
}

// fn pparser() -> Parser[Expression] {
//   // 首先定义空引用
//   let expression_ref : Ref[Parser[Expression]] = { val : fn{ _ => None } }

//   // atomic : Number | LParen expr RParen;
//   let atomic =  // 利用引用定义
//     (lparen.and(ref(expression_ref)).and(rparen).map(fn { ((_, expr), _) => expr}))
//       .or(number)

//   // combine : atomic ( (Mul | Div) atomic)*;
//   let combine = atomic.and(multiply.or(divide).and(atomic).many()).map(fn {
//     ...
//   })

//   // expression : combine ( (Add | Sub) combine)*;
//   expression_ref.val = combine.and(plus.or(minus).and(combine).many()).map(fn {
//     ...
//   })

//   expression_ref.val
// }
typealias Name = String

enum Ast {
  Var(Name)
  Int(Int)
  Add(Ast, Ast)
  Mul(Ast, Ast)
  Let(Name, Ast, Ast)
  If(Ast, Ast, Ast)
} derive(Eq, Show)

enum Knf {
  Var(Name)
  Int(Int)
  Add(Name, Name)
  Mul(Name, Name)
  Let(Name, Knf, Knf)
  If(Name, Knf, Knf)
} derive(Eq, Show)

pub struct AstToKnfEnv {
  mut counter : Int
}

pub fn AstToKnfEnv::new() -> AstToKnfEnv {
  { counter: 0 }
}

/// Generate a fresh variable name
fn AstToKnfEnv::fresh(self : AstToKnfEnv) -> Name {
  let name = "x\{self.counter}"
  self.counter += 1
  name
}

pub fn ast_to_knf(env : AstToKnfEnv, ast : Ast) -> Knf {
  match ast {
    // Trivial cases
    Var(name) => Knf::Var(name)
    Int(i) => Knf::Int(i)
    Add(a, b) => {
      let a_name = env.fresh()
      let b_name = env.fresh()

      // let a_name = <a> in
      // let b_name = <b> in
      // a_name + b_name
      Knf::Let(
        a_name,
        ast_to_knf(env, a),
        Knf::Let(b_name, ast_to_knf(env, b), Knf::Add(a_name, b_name)),
      )
    }
    Mul(a, b) => {
      let a_name = env.fresh()
      let b_name = env.fresh()

      // let a_name = <a> in
      // let b_name = <b> in
      // a_name * b_name
      Knf::Let(
        a_name,
        ast_to_knf(env, a),
        Knf::Let(b_name, ast_to_knf(env, b), Knf::Mul(a_name, b_name)),
      )
    }
    Let(name, value, body) =>
      // let name = <value> in
      // <body>
      Knf::Let(name, ast_to_knf(env, value), ast_to_knf(env, body))
    If(cond, then, els) => {
      let cond_name = env.fresh()

      // let cond_name = <cond> in
      // if cond_name then <then> else <els>
      Knf::Let(
        cond_name,
        ast_to_knf(env, cond),
        Knf::If(cond_name, ast_to_knf(env, then), ast_to_knf(env, els)),
      )
    }
  }
}

fn main {
  let ast = Ast::Add(Ast::Int(1), Ast::Int(2))
  let knf = Knf::Let(
    "x0",
    Knf::Int(1),
    Knf::Let("x1", Knf::Int(2), Knf::Add("x0", "x1")),
  )
  if ast_to_knf(AstToKnfEnv::new(), ast) == knf {
    println("Test passed")
  } else {
    println("Test failed")
  }

  // A more complex example
  let ast = Ast::Let(
    "x",
    Ast::Int(1),
    Ast::If(
      Ast::Var("x"),
      Ast::Add(Ast::Var("x"), Ast::Int(2)),
      Ast::Mul(Ast::Var("x"), Ast::Int(2)),
    ),
  )
  let knf = ast_to_knf(AstToKnfEnv::new(), ast)
  println(knf)
  // Let("x", Int(1),
  // Let("x0", Var("x"), 
  //   If("x0", 
  //     Let("x1", Var("x"), 
  //     Let("x2", Int(2), 
  //       Add("x1", "x2"))),
  //     Let("x3", Var("x"),
  //     Let("x4", Int(2), 
  //       Mul("x3", "x4"))))))
}
