enum Operation {
    MULTIPLY,
    DIVIDE,
    ADD,
    SUBTRACT
}

enum Token {
    NUMBER(f64),
    OPERATION(Operation),
    LPAREN,
    RPAREN,
    END
}

/*
Binary op node - left right nodes set to none 

A lot of the following structure I'm having trouble
deciding on because I'm not sure of implementation details - 
whether ownership will be from two items (the vec and node), etc.

We'll start here and modify. 
*/

struct NumberNodes {
    value: f64
}

struct BinaryOpNodes {
    left: Option<Box<dyn Evaluable>>,
    right: Option<Box<dyn Evaluable>>,
    operation: Operation
}

Trait Evaluable {
    fn eval(&self) -> f64;
}

impl Evaluable for NumberNodes {
    fn eval(&self) -> f64 {
        self.value
    }
}

impl Evaluable for BinaryOpNodes {
    fn eval(&self) -> f64 {
        let left_value = match &self.left {
            Some(node) => node.eval(),
            None => panic!("Left node is not set")
        };

        let right_value = match &self.right {
            Some(node) => node.eval(),
            None => panic!("Right node is not set")
        };

        match self.operation {
            Operation::MULTIPLY => left_value * right_value,
            Operation::DIVIDE => left_value / right_value,
            Operation::ADD => left_value + right_value,
            Operation::SUBTRACT => left_value - right_value
        }
    }
}


