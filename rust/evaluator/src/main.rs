use evaluator::evaluate;
fn main() {
    let args: Vec<String> = std::env::args().collect();
    let input = &args[1];
    let result = evaluate(input);
    println!("Result: {}", result);
}
