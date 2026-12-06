codeunit 50106 "Indent Codeunit"
{
    var
        Total: Integer;

    procedure Run(Value: Integer; var Rec: Record "Indent Table")
    var
        Index: Integer;
        Items: List of [Text];
        Item: Text;
    begin
        if Value > 0 then
            Total := Value
        else
            Total := 0;
        case Value of
            1:
                Total := 1;
            2:
                begin
                    Total := 2;
                end;
            else
                Total := 3;
        end;
        with Rec do
            Validate("No.");
        repeat
            Index += 1;
        until Index > 3;
        for Index := 1 to 3 do
            Total += Index;
        foreach Item in Items do
            Total += 1;
        while Index > 0 do
            Index -= 1;
        asserterror
            Error('Expected');
    end;

    [IntegrationEvent(false, false)]
    local procedure OnRun()
    begin
    end;
}
