report 50102 "Indent Report"
{
    dataset
    {
        dataitem(Item; "Indent Table")
        {
            column(No; "No.")
            {
            }
        }
    }

    requestpage
    {
        layout
        {
            area(Content)
            {
                group(Options)
                {
                    field(ShowDetails; ShowDetails)
                    {
                        ApplicationArea = All;
                    }
                }
            }
        }
    }

    rendering
    {
        layout(Layout)
        {
            Type = RDLC;
            LayoutFile = 'Indent.rdl';
        }
    }

    labels
    {
        Title = 'Title';
    }

    var
        ShowDetails: Boolean;
}
