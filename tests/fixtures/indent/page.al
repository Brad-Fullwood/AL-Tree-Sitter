page 50101 "Indent List"
{
    PageType = List;
    SourceTable = "Indent Table";

    layout
    {
        area(Content)
        {
            repeater(Lines)
            {
                field("No."; Rec."No.")
                {
                    ApplicationArea = All;
                }
            }
        }
    }

    actions
    {
        area(Processing)
        {
            action(Refresh)
            {
                ApplicationArea = All;

                trigger OnAction()
                begin
                    CurrPage.Update();
                end;
            }
        }
    }

    views
    {
        view(First)
        {
            Caption = 'First';
        }
    }
}
