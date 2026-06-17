`timescale 1ns/1ps

module alu_tb;
    reg  [31:0] a;
    reg  [31:0] b;
    reg  [2:0]  op;
    wire [31:0] y;
    wire        zero;

    alu dut (
        .a(a),
        .b(b),
        .op(op),
        .y(y),
        .zero(zero)
    );

    task expect;
        input [31:0] expected;
        begin
            #1;
            if (y !== expected) begin
                $display("FAIL op=%0d a=%0d b=%0d got=%0d expected=%0d", op, a, b, y, expected);
                $finish;
            end
        end
    endtask

    initial begin
        a = 32'd21; b = 32'd2; op = 3'b000; expect(32'd23);
        a = 32'd21; b = 32'd2; op = 3'b001; expect(32'd19);
        a = 32'hF0F0; b = 32'h0FF0; op = 3'b010; expect(32'h00F0);
        a = 32'hF0F0; b = 32'h0FF0; op = 3'b011; expect(32'hFFF0);
        a = 32'hF0F0; b = 32'h0FF0; op = 3'b100; expect(32'hFF00);
        a = 32'd7; b = 32'd7; op = 3'b001; expect(32'd0);

        if (zero !== 1'b1) begin
            $display("FAIL zero flag");
            $finish;
        end

        $display("ALU verification passed");
        $finish;
    end
endmodule

