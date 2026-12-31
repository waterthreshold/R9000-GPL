var tabs = { "wan1": { "name": "WAN 1", "link": "BAS_basic.htm"},
                "wan2": { "name": "WAN 2", "link": "BAS_basicx.htm"},
                "dual_wan": { "name": "Dual WAN Policy", "link": "Dual_wan.htm"},
        }

function show_wan_tabs(cur_tab)
{
        if(getTop(window).have_multi_wan !=1)
                return;
        var tabs_html = '<tr id="labels"><td colspan=2>';
        for(var k in tabs) {
                var tab = tabs[k];
                tabs_html += '<div class="label_unclick" id="'+k+'" onclick="click_tab(\''+k+'\')">\
                        <div class="label_left"></div><div class="label_middle"><b><span>'+tab.name+'</span></b></div>\
                        <div class="label_right"></div></div>';
        }
        tabs_html += '</td></tr>';
        document.write(tabs_html);
        if(cur_tab == "dual_wan")
                document.getElementById(cur_tab).className="label_click label_click-2";
        else
                document.getElementById(cur_tab).className="label_click";
}

function click_tab(tab)
{
        var tab_link = {};
        for(var k in tabs) {
                tab_link[k] = tabs[k].link;
        }
        var cur_tab = {};
        cur_tab[tab] = tab_link[tab]
        delete tab_link[tab];
        if(document.getElementById(tab)) {
                if(tab == "dual_wan")
                        document.getElementById(tab).className = "label_click label_click-2";
                else
                        document.getElementById(tab).className = "label_click";
                for(var k in tab_link) {
                        if(document.getElementById(k)) {
                                document.getElementById(k).className = "label_unclick";
                        }
                }
                location.href = cur_tab[tab];
        }
}

function check_dual_wan(cf)
{
        if( cf.detect_method_rd[0].checked == true )
                cf.hidden_detect_method.value = "dns";
        else if( cf.detect_method_rd[1].checked == true )
                cf.hidden_detect_method.value = "ip";

        cf.hidden_detect_ip.value = cf.DAddr1.value+'.'+cf.DAddr2.value+'.'+cf.DAddr3.value+'.'+cf.DAddr4.value;
        if( cf.detect_method_rd[0].checked == true )
        {
                if( cf.hostname_tx.value == "" )
                {
                        alert("$hostname_null");
                        return false;
                }
        }

        if( cf.detect_method_rd[1].checked == true )
        {
                if( cf.hidden_detect_ip.value != "..." )
                {
                        if(checkipaddr(cf.hidden_detect_ip.value)==false)
                        {
                                alert("$invalid_myip");
                                return false;
                        }
                }
                else
                {
                        alert("$invalid_myip");
                        return false;
                }
        }
        cf.submit();
        return true;
}

function goto_wanx_page()
{
        if(old_wan_type == "pptp")
                this.location.href="BAS_pptpx.htm";
	else if(old_wan_type == "l2tp")
                this.location.href="BAS_l2tpx.htm";
        else
                this.location.href="BAS_pppoex.htm";
}

function change_servx(cf)
{
        if(cf.login_type.value =="PPTP")
                this.location.href="BAS_pptpx.htm";
        else if(cf.login_type.value =="L2TP")
                this.location.href="BAS_l2tpx.htm";
        else
                this.location.href="BAS_pppoex.htm";  
}