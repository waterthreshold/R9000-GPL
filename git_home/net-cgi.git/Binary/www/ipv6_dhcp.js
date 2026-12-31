function check_ipv6_dhcp(cf)
{
	for(i=0;i<cf.ipv6_system.value.length;i++)
	{
		if(isValidChar(cf.ipv6_system.value.charCodeAt(i))==false)
		{
			alert("$acname_not_allowed");
			return false;
		}
	}

	//modify according to bug98964
	var pattern=/(?=^.{1,255}$)(^[a-zA-Z]([-a-zA-Z0-9]{0,61}[a-zA-Z0-9])?(\.[a-zA-Z]([-a-zA-Z0-9]{0,61}[a-zA-Z0-9])?)*$)/;
	if(cf.domainName.value != "" && (cf.domainName.value.match(pattern)==null || cf.domainName.value.match(pattern)[0]!=cf.domainName.value)){
		alert("$doname_not_allowed");
		return false;
	}

/*
	for(i=0;i<cf.domainName.value.length;i++)
	{
		if(isValidDdnsHost(cf.domainName.value.charCodeAt(i))==false)
		{
			alert("$doname_not_allowed");
			return false;
		}
	}

	//domain name must start with a letter, end with a letter or digit.
	if(cf.domainName.value != ""
		&& (isValidLetter(cf.domainName.value.charCodeAt(0))==false ||isValidNumLetter(cf.domainName.value.charCodeAt(cf.domainName.value.length-1))==false))
	{
		alert("$doname_not_allowed");
		return false;
	}
*/
	if(getTop(window).ipv6_dns_manual == 1)
	{
		if(checkIPv6DNS(cf) == false)
			return false;
	}

	if(ipv6_save_common(cf) == false)
                return false;
	if(have_mapt && cf.cb_enable.checked == true && check_mapt(cf) == false)
		return false;
	return true;
}

function check_ipv6_plus(cf)
{
	if(confirm("$nh_warning_str1") == false)
		return false;
	if(cf.enable_nd_proxy.checked == true)
		cf.hid_enable_nd.value=1;
	else
		cf.hid_enable_nd.value=0;
	return true;
}

function check_ipv6_dslite(cf)
{
	if(confirm("$nh_warning_str1") == false)
		return false;
	if(cf.hid_aftr_ipv6.value == "1"){
		if(cf.aftr_ipv6_addr.value == "")
		{
			alert("Empty Manual Config AFTR IPv6 Address!");
			return false;
		}

		var tmp = cf.aftr_ipv6_addr.value;
		if(tmp.slice(0, 7) == "http://")
			tmp = tmp.slice(7);
		else if(tmp.slice(0, 8) == "https://")
			tmp = tmp.slice(8);
		var i = tmp.indexOf("/");
		i == -1? i=tmp.length: i=i;
		tmp = tmp.slice(0, i);
		ipv6_array=tmp.split(':');
		var isIpv6IP = /^[0-9A-Fa-f:]+$$/g.test(tmp);
		var is_fqdn_addr = /^(www\.)?[-a-zA-Z0-9]+(\.[-a-zA-Z0-9]+)+$$/g.test(tmp);
		if(isIpv6IP)
		{
			if(ipv6_array.length<4 || ipv6_array.length>8)
			{
				alert("Invalid Manual Config AFTR IPv6 Address!");
				return false;
			}
		}
		else if(!is_fqdn_addr)
		{
			alert("Invalid Manual Config AFTR IPv6 Address!");
			return false;
		}
	}
	if(cf.enable_nd_proxy.checked == true)
		cf.hid_enable_nd.value=1;
	else
		cf.hid_enable_nd.value=0;
	return true;
}
